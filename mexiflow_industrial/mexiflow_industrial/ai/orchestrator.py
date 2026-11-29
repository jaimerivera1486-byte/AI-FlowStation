"""MexiFLOW Industrial — AI Orchestrator

Routes analysis requests to specialist agents, manages dual-agent challenges,
and coordinates the AI analysis pipeline.
"""

from __future__ import annotations

from typing import List, Dict, Any, Optional
from datetime import datetime, timezone
from dataclasses import dataclass
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select
import asyncio
import json

from mexiflow_industrial.ai.providers import (
    ModelProvider, ProviderFactory, CompletionRequest, ChatMessage
)
from mexiflow_industrial.domain.models import (
    AnalysisRequest, AIResponse, AIAgentRole, AIModel, ModelProvider as DBModelProvider,
    DualAgentChallenge, OperatorDecision
)
from mexiflow_industrial.core.logging import get_structured_logger, log_audit
from mexiflow_industrial.config import get_config


logger = get_structured_logger("ai.orchestrator")


@dataclass
class SpecialistContext:
    """Context for specialist analysis."""
    request: AnalysisRequest
    role: AIAgentRole
    model: AIModel
    db_provider: DBModelProvider
    evidence: Dict[str, Any]


class AIOrchestrator:
    """Orchestrates AI specialist analysis."""
    
    def __init__(self, db: AsyncSession):
        self.db = db
        self.config = get_config().ai
    
    async def process_analysis_request(self, request_id: str) -> AnalysisRequest:
        """Process a complete analysis request through all assigned specialists."""
        # Get request
        request = await self.db.get(AnalysisRequest, request_id)
        if not request:
            raise ValueError(f"Analysis request {request_id} not found")
        
        # Update status
        request.status = "ROUTING"
        request.started_at = datetime.now(timezone.utc)
        await self.db.flush()
        
        try:
            # Process each assigned role
            for role_code in request.assigned_roles:
                await self._process_specialist_role(request, role_code)
            
            # Run dual-agent challenge if enabled and we have 2+ responses
            if self.config.dual_agent_challenge_enabled and len(request.responses) >= 2:
                await self._run_dual_agent_challenge(request)
            
            # Mark complete
            request.status = "COMPLETED"
            request.completed_at = datetime.now(timezone.utc)
            
        except Exception as e:
            request.status = "FAILED"
            logger.error("Analysis request failed", request_id=request_id, error=str(e))
            raise
        
        await self.db.flush()
        return request
    
    async def _process_specialist_role(self, request: AnalysisRequest, role_code: str) -> AIResponse:
        """Process analysis for a single specialist role."""
        # Get role definition
        role_result = await self.db.execute(
            select(AIAgentRole).where(AIAgentRole.role_code == role_code)
        )
        role = role_result.scalar_one_or_none()
        if not role:
            raise ValueError(f"Role {role_code} not found")
        
        # Select model (use role preferences or default)
        model = await self._select_model(role)
        if not model:
            raise ValueError(f"No available model for role {role_code}")
        
        # Get provider
        db_provider = await self.db.get(DBModelProvider, model.provider_id)
        if not db_provider:
            raise ValueError(f"Provider not found for model {model.model_code}")
        
        provider = await ProviderFactory.get_best_provider([db_provider.provider_code])
        if not provider:
            # Create provider from config
            provider_config = get_provider_config(db_provider.provider_code)
            provider = ProviderFactory.create_provider(db_provider.provider_code, provider_config)
        
        # Gather evidence
        evidence = await self._gather_evidence(request.evidence_refs)
        
        # Build context
        context = self._build_context(request, role, evidence)
        
        # Create completion request
        completion_request = self._build_completion_request(request, role, model, context)
        
        # Execute
        logger.info("Invoking specialist", role=role_code, model=model.model_code)
        start = datetime.now(timezone.utc)
        
        try:
            response = await provider.chat_completion(completion_request)
            latency_ms = int((datetime.now(timezone.utc) - start).total_seconds() * 1000)
            
            # Parse structured response
            parsed_content = self._parse_response(response.content)
            
            # Create AI response record
            ai_response = AIResponse(
                request_id=request.id,
                role_id=role.id,
                model_id=model.id,
                content=response.content,
                reasoning=parsed_content.get("reasoning"),
                evidence_cited=parsed_content.get("evidence_cited", []),
                confidence=parsed_content.get("confidence", 0.5),
                uncertainty_notes=parsed_content.get("uncertainty_notes"),
                hypotheses=parsed_content.get("hypotheses", []),
                recommendations=parsed_content.get("recommendations", []),
                raw_response=response.raw_response,
                latency_ms=latency_ms,
                token_usage=response.usage,
                status=response.finish_reason if response.finish_reason != "error" else "ERROR",
            )
            self.db.add(ai_response)
            await self.db.flush()
            
            logger.info("Specialist response received", role=role_code, confidence=ai_response.confidence)
            return ai_response
            
        except Exception as e:
            logger.error("Specialist invocation failed", role=role_code, error=str(e))
            # Create error response
            ai_response = AIResponse(
                request_id=request.id,
                role_id=role.id,
                model_id=model.id,
                content=f"Error: {str(e)}",
                confidence=0.0,
                status="ERROR",
            )
            self.db.add(ai_response)
            await self.db.flush()
            return ai_response
    
    async def _select_model(self, role: AIAgentRole) -> Optional[AIModel]:
        """Select best model for role based on preferences."""
        prefs = role.model_preferences or {}
        preferred_providers = prefs.get("providers", [])
        preferred_models = prefs.get("models", [])
        
        # Build query
        query = select(AIModel).where(AIModel.is_active == True)
        
        if preferred_models:
            query = query.where(AIModel.model_code.in_(preferred_models))
        
        if preferred_providers:
            query = query.join(DBModelProvider).where(DBModelProvider.provider_code.in_(preferred_providers))
        
        # Order by cost (prefer cheaper for routine tasks)
        query = query.order_by(AIModel.cost_input_per_mtok + AIModel.cost_output_per_mtok)
        
        result = await self.db.execute(query)
        return result.scalars().first()
    
    async def _gather_evidence(self, evidence_refs: List[str]) -> Dict[str, Any]:
        """Gather evidence from references."""
        evidence = {
            "measurements": [],
            "events": [],
            "incidents": [],
            "maintenance": [],
            "assets": [],
        }
        
        # This would query the database for each reference
        # For now, return empty structure
        return evidence
    
    def _build_context(
        self,
        request: AnalysisRequest,
        role: AIAgentRole,
        evidence: Dict[str, Any],
    ) -> str:
        """Build context string for specialist."""
        context_parts = [
            f"ROLE: {role.name} ({role.role_code})",
            f"RESPONSIBILITIES: {role.description}",
            f"TRIGGER: {request.trigger_type}",
            f"PRIORITY: {request.priority}",
            "",
            "CONTEXT:",
            json.dumps(request.context, indent=2),
            "",
            "EVIDENCE:",
            json.dumps(evidence, indent=2, default=str),
        ]
        return "\n".join(context_parts)
    
    def _build_completion_request(
        self,
        request: AnalysisRequest,
        role: AIAgentRole,
        model: AIModel,
        context: str,
    ) -> CompletionRequest:
        """Build completion request for the model."""
        messages = [
            ChatMessage(role="system", content=role.system_prompt),
            ChatMessage(role="user", content=context),
        ]
        
        prefs = role.model_preferences or {}
        
        return CompletionRequest(
            messages=messages,
            model=model.model_code,
            temperature=prefs.get("temperature", 0.3),
            max_tokens=prefs.get("max_tokens", 4096),
            response_format={"type": "json_object"} if prefs.get("json_output", True) else None,
        )
    
    def _parse_response(self, content: str) -> Dict[str, Any]:
        """Parse structured JSON response from model."""
        try:
            return json.loads(content)
        except json.JSONDecodeError:
            # Try to extract JSON from markdown code blocks
            import re
            json_match = re.search(r'```(?:json)?\s*(\{.*?\})\s*```', content, re.DOTALL)
            if json_match:
                try:
                    return json.loads(json_match.group(1))
                except json.JSONDecodeError:
                    pass
            
            # Return raw content as fallback
            return {
                "raw_content": content,
                "confidence": 0.3,
                "uncertainty_notes": "Failed to parse structured response",
            }
    
    async def _run_dual_agent_challenge(self, request: AnalysisRequest) -> DualAgentChallenge:
        """Run dual-agent challenge between first two responses."""
        responses = request.responses[:2]
        if len(responses) < 2:
            return None
        
        primary = responses[0]
        challenger = responses[1]
        
        # Analyze disagreements
        disagreements = self._analyze_disagreements(primary, challenger)
        
        # Build consolidated recommendation
        consolidated = self._build_consolidated_recommendation(primary, challenger, disagreements)
        
        # Create challenge record
        challenge = DualAgentChallenge(
            request_id=request.id,
            primary_response_id=primary.id,
            challenger_response_id=challenger.id,
            disagreements=disagreements,
            consensus_reached=len(disagreements) == 0,
            consolidated_recommendation=consolidated,
        )
        self.db.add(challenge)
        await self.db.flush()
        
        # Update request status
        request.status = "CHALLENGE_PHASE"
        await self.db.flush()
        
        logger.info("Dual-agent challenge completed", 
                   request_id=request.id,
                   disagreements=len(disagreements),
                   consensus=len(disagreements) == 0)
        
        return challenge
    
    def _analyze_disagreements(self, primary: AIResponse, challenger: AIResponse) -> List[Dict]:
        """Analyze disagreements between two responses."""
        disagreements = []
        
        # Confidence difference
        if abs(primary.confidence - challenger.confidence) > 0.3:
            disagreements.append({
                "point": "confidence_assessment",
                "primary_view": f"confidence={primary.confidence:.2f}",
                "challenger_view": f"confidence={challenger.confidence:.2f}",
                "severity": "medium",
            })
        
        # Recommendations
        primary_recs = {r.get("action"): r for r in primary.recommendations if isinstance(r, dict)}
        challenger_recs = {r.get("action"): r for r in challenger.recommendations if isinstance(r, dict)}
        
        all_actions = set(primary_recs.keys()) | set(challenger_recs.keys())
        for action in all_actions:
            p_rec = primary_recs.get(action)
            c_rec = challenger_recs.get(action)
            
            if p_rec and not c_rec:
                disagreements.append({
                    "point": f"recommendation:{action}",
                    "primary_view": "recommended",
                    "challenger_view": "not mentioned",
                    "severity": "high",
                })
            elif c_rec and not p_rec:
                disagreements.append({
                    "point": f"recommendation:{action}",
                    "primary_view": "not mentioned",
                    "challenger_view": "recommended",
                    "severity": "high",
                })
            elif p_rec and c_rec and p_rec.get("risk_level") != c_rec.get("risk_level"):
                disagreements.append({
                    "point": f"risk_assessment:{action}",
                    "primary_view": f"risk={p_rec.get('risk_level')}",
                    "challenger_view": f"risk={c_rec.get('risk_level')}",
                    "severity": "high",
                })
        
        return disagreements
    
    def _build_consolidated_recommendation(
        self,
        primary: AIResponse,
        challenger: AIResponse,
        disagreements: List[Dict],
    ) -> str:
        """Build consolidated recommendation."""
        lines = [
            "CONSOLIDATED RECOMMENDATION (Dual-Agent Challenge)",
            "=" * 50,
            "",
        ]
        
        if not disagreements:
            lines.append("CONSENSUS: Both agents agree on the assessment.")
        else:
            lines.append(f"DISAGREEMENTS IDENTIFIED: {len(disagreements)}")
            for d in disagreements:
                lines.append(f"  - {d['point']}: Primary={d['primary_view']} | Challenger={d['challenger_view']} [{d['severity']}]")
        
        lines.extend(["", "PRIMARY ANALYST RECOMMENDATIONS:"])
        for r in primary.recommendations:
            if isinstance(r, dict):
                lines.append(f"  - {r.get('action', 'N/A')}: {r.get('description', 'N/A')} [risk={r.get('risk_level', 'N/A')}]")
        
        lines.extend(["", "CHALLENGER RECOMMENDATIONS:"])
        for r in challenger.recommendations:
            if isinstance(r, dict):
                lines.append(f"  - {r.get('action', 'N/A')}: {r.get('description', 'N/A')} [risk={r.get('risk_level', 'N/A')}]")
        
        return "\n".join(lines)
    
    async def record_operator_decision(self, decision_data: Dict[str, Any]) -> OperatorDecision:
        """Record operator's decision on AI analysis."""
        decision = OperatorDecision(**decision_data)
        self.db.add(decision)
        await self.db.flush()
        
        log_audit(
            action="ai.operator_decision",
            resource_type="ai",
            resource_id=decision.id,
            actor_id=decision.operator_id,
            details={
                "request_id": decision.request_id,
                "decision": decision.decision,
            },
            result="SUCCESS",
        )
        
        return decision


# ─── Export ───

__all__ = ["AIOrchestrator", "SpecialistContext"]