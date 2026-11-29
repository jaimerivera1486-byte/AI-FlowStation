"""MexiFLOW Industrial — AI Model Provider Abstraction

Abstract interface for AI model providers with fallback support.
"""

from __future__ import annotations

from abc import ABC, abstractmethod
from typing import List, Dict, Any, Optional, AsyncGenerator
from dataclasses import dataclass
from datetime import datetime, timezone
import json
import asyncio

from mexiflow_industrial.core.logging import get_structured_logger
from mexiflow_industrial.config import get_config, AIConfig


logger = get_structured_logger("ai.providers")


# ─── Data Models ───

@dataclass
class ChatMessage:
    """Chat message for LLM."""
    role: str  # system, user, assistant
    content: str
    metadata: Optional[Dict[str, Any]] = None


@dataclass
class CompletionRequest:
    """Request for model completion."""
    messages: List[ChatMessage]
    model: str
    temperature: float = 0.7
    max_tokens: int = 2048
    top_p: float = 1.0
    frequency_penalty: float = 0.0
    presence_penalty: float = 0.0
    stop: Optional[List[str]] = None
    stream: bool = False
    response_format: Optional[Dict[str, str]] = None  # e.g., {"type": "json_object"}
    tools: Optional[List[Dict]] = None
    tool_choice: Optional[str] = None


@dataclass
class CompletionResponse:
    """Response from model completion."""
    content: str
    model: str
    provider: str
    finish_reason: str
    usage: Dict[str, int]  # prompt_tokens, completion_tokens, total_tokens
    latency_ms: int
    raw_response: Any = None
    tool_calls: Optional[List[Dict]] = None


@dataclass
class EmbeddingRequest:
    """Request for embeddings."""
    texts: List[str]
    model: str


@dataclass
class EmbeddingResponse:
    """Response with embeddings."""
    embeddings: List[List[float]]
    model: str
    provider: str
    usage: Dict[str, int]
    latency_ms: int


@dataclass
class ProviderCapabilities:
    """Provider capability description."""
    chat: bool = True
    completion: bool = True
    embedding: bool = False
    function_calling: bool = False
    vision: bool = False
    streaming: bool = True
    max_context: int = 4096
    supported_models: List[str] = None


# ─── Abstract Provider Interface ───

class ModelProvider(ABC):
    """Abstract base class for AI model providers."""
    
    def __init__(self, config: Dict[str, Any]):
        self.config = config
        self.provider_name = self.__class__.__name__.replace("Provider", "").lower()
    
    @property
    @abstractmethod
    def capabilities(self) -> ProviderCapabilities:
        """Return provider capabilities."""
        pass
    
    @abstractmethod
    async def chat_completion(self, request: CompletionRequest) -> CompletionResponse:
        """Perform chat completion."""
        pass
    
    @abstractmethod
    async def get_embeddings(self, request: EmbeddingRequest) -> EmbeddingResponse:
        """Get embeddings for texts."""
        pass
    
    @abstractmethod
    async def health_check(self) -> bool:
        """Check if provider is healthy."""
        pass
    
    @abstractmethod
    async def list_models(self) -> List[str]:
        """List available models."""
        pass
    
    async def stream_chat_completion(
        self, request: CompletionRequest
    ) -> AsyncGenerator[str, None]:
        """Stream chat completion (default: fallback to non-streaming)."""
        response = await self.chat_completion(request)
        # Simulate streaming by yielding in chunks
        words = response.content.split()
        for i, word in enumerate(words):
            yield word + (" " if i < len(words) - 1 else "")
            await asyncio.sleep(0.01)


# ─── Provider Implementations ───

class MockProvider(ModelProvider):
    """Mock provider for testing and development."""
    
    def __init__(self, config: Dict[str, Any]):
        super().__init__(config)
        self._healthy = True
        self._models = config.get("models", ["mock-model-v1"])
    
    @property
    def capabilities(self) -> ProviderCapabilities:
        return ProviderCapabilities(
            chat=True,
            completion=True,
            embedding=True,
            function_calling=False,
            vision=False,
            streaming=True,
            max_context=4096,
            supported_models=self._models,
        )
    
    async def chat_completion(self, request: CompletionRequest) -> CompletionResponse:
        """Return mock response."""
        await asyncio.sleep(0.1)  # Simulate latency
        
        # Generate contextual mock response based on messages
        last_msg = request.messages[-1] if request.messages else ChatMessage(role="user", content="")
        
        if "analyze" in last_msg.content.lower() or "incident" in last_msg.content.lower():
            content = json.dumps({
                "assessment": "Mock analysis: Equipment shows signs of abnormal vibration pattern consistent with bearing wear.",
                "confidence": 0.75,
                "evidence_cited": ["measurement_001", "measurement_002"],
                "recommendations": [
                    {"action": "schedule_inspection", "target": "P-101", "priority": "HIGH", "description": "Schedule bearing inspection within 24 hours"},
                    {"action": "increase_monitoring", "target": "P-101", "priority": "MEDIUM", "description": "Increase vibration monitoring frequency to 1Hz"}
                ],
                "uncertainty": "Limited historical data for this specific pump model",
            })
        elif "challenge" in last_msg.content.lower():
            content = json.dumps({
                "disagreements": [
                    {"point": "root_cause", "primary": "bearing_wear", "challenger": "misalignment", "severity": "high"},
                    {"point": "recommendation", "primary": "replace_bearing", "challenger": "check_alignment_first", "severity": "medium"}
                ],
                "consensus_reached": False,
                "consolidated": "Both bearing wear and misalignment are possible. Recommend checking alignment first as it's non-invasive, then plan bearing inspection."
            })
        else:
            content = f"Mock response to: {last_msg.content[:100]}"
        
        return CompletionResponse(
            content=content,
            model=request.model,
            provider=self.provider_name,
            finish_reason="stop",
            usage={
                "prompt_tokens": len(str(request.messages)) // 4,
                "completion_tokens": len(content) // 4,
                "total_tokens": (len(str(request.messages)) + len(content)) // 4,
            },
            latency_ms=100,
            raw_response={"mock": True},
        )
    
    async def get_embeddings(self, request: EmbeddingRequest) -> EmbeddingResponse:
        """Return mock embeddings."""
        import random
        embeddings = [[random.uniform(-1, 1) for _ in range(384)] for _ in request.texts]
        return EmbeddingResponse(
            embeddings=embeddings,
            model=request.model,
            provider=self.provider_name,
            usage={"total_tokens": sum(len(t) for t in request.texts) // 4},
            latency_ms=50,
        )
    
    async def health_check(self) -> bool:
        return self._healthy
    
    async def list_models(self) -> List[str]:
        return self._models
    
    def set_healthy(self, healthy: bool):
        self._healthy = healthy


class OllamaProvider(ModelProvider):
    """Ollama local LLM provider."""
    
    def __init__(self, config: Dict[str, Any]):
        super().__init__(config)
        self.base_url = config.get("base_url", "http://localhost:11434")
        self._models = config.get("models", [])
        self._session = None
    
    @property
    def capabilities(self) -> ProviderCapabilities:
        return ProviderCapabilities(
            chat=True,
            completion=True,
            embedding=True,
            function_calling=False,
            vision=False,
            streaming=True,
            max_context=8192,
            supported_models=self._models,
        )
    
    async def _get_session(self):
        if self._session is None:
            import aiohttp
            self._session = aiohttp.ClientSession()
        return self._session
    
    async def chat_completion(self, request: CompletionRequest) -> CompletionResponse:
        session = await self._get_session()
        
        # Convert messages to Ollama format
        ollama_messages = [
            {"role": m.role, "content": m.content}
            for m in request.messages
        ]
        
        payload = {
            "model": request.model,
            "messages": ollama_messages,
            "stream": False,
            "options": {
                "temperature": request.temperature,
                "num_predict": request.max_tokens,
                "top_p": request.top_p,
            },
        }
        
        if request.response_format and request.response_format.get("type") == "json_object":
            payload["format"] = "json"
        
        import time
        start = time.time()
        
        async with session.post(f"{self.base_url}/api/chat", json=payload) as resp:
            if resp.status != 200:
                error = await resp.text()
                raise Exception(f"Ollama error: {error}")
            data = await resp.json()
        
        latency_ms = int((time.time() - start) * 1000)
        
        return CompletionResponse(
            content=data["message"]["content"],
            model=request.model,
            provider="ollama",
            finish_reason="stop",
            usage={
                "prompt_tokens": data.get("prompt_eval_count", 0),
                "completion_tokens": data.get("eval_count", 0),
                "total_tokens": data.get("prompt_eval_count", 0) + data.get("eval_count", 0),
            },
            latency_ms=latency_ms,
            raw_response=data,
        )
    
    async def get_embeddings(self, request: EmbeddingRequest) -> EmbeddingResponse:
        session = await self._get_session()
        
        payload = {
            "model": request.model,
            "input": request.texts,
        }
        
        import time
        start = time.time()
        
        async with session.post(f"{self.base_url}/api/embed", json=payload) as resp:
            if resp.status != 200:
                error = await resp.text()
                raise Exception(f"Ollama embed error: {error}")
            data = await resp.json()
        
        latency_ms = int((time.time() - start) * 1000)
        
        return EmbeddingResponse(
            embeddings=data["embeddings"],
            model=request.model,
            provider="ollama",
            usage={"total_tokens": sum(len(t) for t in request.texts) // 4},
            latency_ms=latency_ms,
        )
    
    async def health_check(self) -> bool:
        try:
            session = await self._get_session()
            async with session.get(f"{self.base_url}/api/tags") as resp:
                return resp.status == 200
        except Exception:
            return False
    
    async def list_models(self) -> List[str]:
        try:
            session = await self._get_session()
            async with session.get(f"{self.base_url}/api/tags") as resp:
                if resp.status == 200:
                    data = await resp.json()
                    return [m["name"] for m in data.get("models", [])]
        except Exception:
            pass
        return self._models
    
    async def close(self):
        if self._session:
            await self._session.close()
            self._session = None


class OpenAIProvider(ModelProvider):
    """OpenAI API provider."""
    
    def __init__(self, config: Dict[str, Any]):
        super().__init__(config)
        self.api_key = config.get("api_key")
        self.base_url = config.get("base_url", "https://api.openai.com/v1")
        self._models = config.get("models", ["gpt-4o", "gpt-4o-mini", "gpt-3.5-turbo"])
        self._client = None
    
    @property
    def capabilities(self) -> ProviderCapabilities:
        return ProviderCapabilities(
            chat=True,
            completion=True,
            embedding=True,
            function_calling=True,
            vision=True,
            streaming=True,
            max_context=128000,
            supported_models=self._models,
        )
    
    async def _get_client(self):
        if self._client is None:
            from openai import AsyncOpenAI
            self._client = AsyncOpenAI(
                api_key=self.api_key,
                base_url=self.base_url,
            )
        return self._client
    
    async def chat_completion(self, request: CompletionRequest) -> CompletionResponse:
        client = await self._get_client()
        
        messages = [
            {"role": m.role, "content": m.content}
            for m in request.messages
        ]
        
        kwargs = {
            "model": request.model,
            "messages": messages,
            "temperature": request.temperature,
            "max_tokens": request.max_tokens,
            "top_p": request.top_p,
        }
        
        if request.response_format:
            kwargs["response_format"] = request.response_format
        if request.tools:
            kwargs["tools"] = request.tools
        if request.tool_choice:
            kwargs["tool_choice"] = request.tool_choice
        
        import time
        start = time.time()
        
        response = await client.chat.completions.create(**kwargs)
        
        latency_ms = int((time.time() - start) * 1000)
        
        choice = response.choices[0]
        
        return CompletionResponse(
            content=choice.message.content or "",
            model=request.model,
            provider="openai",
            finish_reason=choice.finish_reason,
            usage={
                "prompt_tokens": response.usage.prompt_tokens,
                "completion_tokens": response.usage.completion_tokens,
                "total_tokens": response.usage.total_tokens,
            },
            latency_ms=latency_ms,
            raw_response=response.model_dump(),
            tool_calls=[tc.model_dump() for tc in choice.message.tool_calls] if choice.message.tool_calls else None,
        )
    
    async def get_embeddings(self, request: EmbeddingRequest) -> EmbeddingResponse:
        client = await self._get_client()
        
        import time
        start = time.time()
        
        response = await client.embeddings.create(
            model=request.model,
            input=request.texts,
        )
        
        latency_ms = int((time.time() - start) * 1000)
        
        return EmbeddingResponse(
            embeddings=[d.embedding for d in response.data],
            model=request.model,
            provider="openai",
            usage={"total_tokens": response.usage.total_tokens},
            latency_ms=latency_ms,
        )
    
    async def health_check(self) -> bool:
        try:
            client = await self._get_client()
            await client.models.list()
            return True
        except Exception:
            return False
    
    async def list_models(self) -> List[str]:
        try:
            client = await self._get_client()
            models = await client.models.list()
            return [m.id for m in models.data]
        except Exception:
            return self._models
    
    async def close(self):
        if self._client:
            await self._client.close()
            self._client = None


# ─── Provider Factory ───

class ProviderFactory:
    """Factory for creating model providers."""
    
    _providers: Dict[str, ModelProvider] = {}
    _provider_classes = {
        "mock": MockProvider,
        "ollama": OllamaProvider,
        "openai": OpenAIProvider,
    }
    
    @classmethod
    def register_provider(cls, name: str, provider_class: type):
        """Register a custom provider class."""
        cls._provider_classes[name] = provider_class
    
    @classmethod
    def create_provider(cls, provider_type: str, config: Dict[str, Any]) -> ModelProvider:
        """Create a provider instance."""
        provider_type = provider_type.lower()
        
        if provider_type not in cls._provider_classes:
            raise ValueError(f"Unknown provider type: {provider_type}")
        
        provider_class = cls._provider_classes[provider_type]
        provider = provider_class(config)
        
        cls._providers[provider_type] = provider
        return provider
    
    @classmethod
    def get_provider(cls, provider_type: str) -> Optional[ModelProvider]:
        """Get existing provider instance."""
        return cls._providers.get(provider_type.lower())
    
    @classmethod
    async def get_best_provider(
        cls,
        preferred: List[str],
        capability: Optional[str] = None,
    ) -> Optional[ModelProvider]:
        """Get the first healthy provider from preferred list."""
        for provider_type in preferred:
            provider = cls.get_provider(provider_type)
            if provider is None:
                # Try to create from config
                config = get_config()
                provider_config = config.ai.model_provider_configs.get(provider_type, {})
                if provider_config:
                    provider = cls.create_provider(provider_type, provider_config)
                else:
                    continue
            
            if await provider.health_check():
                if capability is None or getattr(provider.capabilities, capability, False):
                    return provider
        
        return None
    
    @classmethod
    async def close_all(cls):
        """Close all provider connections."""
        for provider in cls._providers.values():
            if hasattr(provider, "close"):
                await provider.close()
        cls._providers.clear()


# ─── Configuration Helper ───

def get_provider_config(provider_type: str) -> Dict[str, Any]:
    """Get provider configuration from main config."""
    config = get_config()
    return config.ai.model_provider_configs.get(provider_type, {})


# ─── Export ───

__all__ = [
    "ModelProvider",
    "ProviderFactory",
    "ChatMessage",
    "CompletionRequest",
    "CompletionResponse",
    "EmbeddingRequest",
    "EmbeddingResponse",
    "ProviderCapabilities",
    "MockProvider",
    "OllamaProvider",
    "OpenAIProvider",
    "get_provider_config",
]