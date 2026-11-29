"""MexiFLOW Industrial — Operator Control Center Dashboard

Extends AI-FlowStation dashboard with industrial views:
- Industrial Overview
- Facilities & Sectors
- Asset Registry
- Live Telemetry
- Events & Alarms
- Incident Management
- AI Specialist Desk
- Recommendations & Evidence
- Integration Health
- Audit History
"""

from __future__ import annotations

import json
import time
import asyncio
from datetime import datetime, timezone, timedelta
from pathlib import Path
from typing import Any, Dict, List, Optional
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs

from mexiflow_industrial.config import get_config, DashboardConfig
from mexiflow_industrial.core.logging import get_structured_logger
from mexiflow_industrial.core.database import get_session, check_database_health
from mexiflow_industrial.domain.models import (
    Facility, Asset, Measurement, Event, Incident, AnalysisRequest, AIResponse
)
from mexiflow_industrial.services.telemetry import TelemetryService
from mexiflow_industrial.services.events import EventService
from mexiflow_industrial.services.incidents import IncidentService


logger = get_structured_logger("web.dashboard")


class IndustrialDashboard:
    """Industrial operator control center dashboard."""
    
    def __init__(self, repo_root: Path):
        self.repo_root = repo_root
        self.start_time = time.time()
        self.config = get_config()
        self.dashboard_config: DashboardConfig = self.config.dashboard
    
    async def collect_industrial_status(self) -> Dict[str, Any]:
        """Collect all industrial status data."""
        async with get_session() as db:
            # Facilities overview
            facilities_result = await db.execute(
                select(Facility).where(Facility.is_active == True)
            )
            facilities = list(facilities_result.scalars().all())
            
            # Asset summary
            asset_result = await db.execute(
                select(Asset.asset_type, func.count(Asset.id))
                .where(Asset.is_active == True)
                .group_by(Asset.asset_type)
            )
            asset_counts = dict(asset_result.all())
            
            # Telemetry summary
            telemetry_service = TelemetryService(db)
            stale_points = await telemetry_service.detect_stale_telemetry()
            
            # Events summary
            event_service = EventService(db)
            event_summary = await event_service.get_event_summary()
            
            # Incidents summary
            incident_service = IncidentService(db)
            incident_summary = await incident_service.get_incident_summary()
            
            # AI analyses
            ai_result = await db.execute(
                select(AnalysisRequest)
                .where(AnalysisRequest.status.in_(["QUEUED", "ROUTING", "IN_PROGRESS", "CHALLENGE_PHASE"]))
                .order_by(AnalysisRequest.created_at.desc())
                .limit(10)
            )
            pending_analyses = list(ai_result.scalars().all())
            
            # Recent AI responses
            response_result = await db.execute(
                select(AIResponse)
                .order_by(AIResponse.created_at.desc())
                .limit(10)
            )
            recent_responses = list(response_result.scalars().all())
            
            return {
                "timestamp": datetime.now(timezone.utc).isoformat(),
                "uptime_seconds": time.time() - self.start_time,
                "facilities": [
                    {
                        "id": f.id,
                        "code": f.code,
                        "name": f.name,
                        "type": f.facility_type,
                        "status": f.status,
                    }
                    for f in facilities
                ],
                "assets": {
                    "by_type": asset_counts,
                    "total": sum(asset_counts.values()),
                },
                "telemetry": {
                    "stale_points": len(stale_points),
                    "stale_details": [
                        {"asset_id": tp.asset_id, "name": tp.name} for tp in stale_points[:10]
                    ],
                },
                "events": event_summary,
                "incidents": incident_summary,
                "ai": {
                    "pending_analyses": len(pending_analyses),
                    "analyses": [
                        {
                            "id": a.id,
                            "trigger_type": a.trigger_type,
                            "status": a.status,
                            "roles": a.assigned_roles,
                            "priority": a.priority,
                        }
                        for a in pending_analyses
                    ],
                    "recent_responses": [
                        {
                            "id": r.id,
                            "role_id": r.role_id,
                            "confidence": r.confidence,
                            "status": r.status,
                        }
                        for r in recent_responses
                    ],
                },
                "integrations": {
                    "fc_flow": {"status": "STUB", "available": False},
                    "peu": {"status": "STUB", "available": False, "protected_execution": False},
                },
            }
    
    def get_dashboard_html(self) -> str:
        """Generate the industrial dashboard HTML."""
        return '''<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
    <title>MexiFLOW Industrial — Operator Control Center</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; }
        :root {
            --bg: #0a0f1a;
            --bg-elevated: #111827;
            --border: #1e293b;
            --text: #e2e8f0;
            --text-dim: #64748b;
            --accent: #00d4aa;
            --accent-dim: #00d4aa33;
            --warning: #fbbf24;
            --danger: #ef4444;
            --success: #22c55e;
            --info: #3b82f6;
            --purple: #a855f7;
        }
        @media (prefers-color-scheme: light) {
            :root {
                --bg: #f8fafc;
                --bg-elevated: #ffffff;
                --border: #e2e8f0;
                --text: #1e293b;
                --text-dim: #64748b;
            }
        }
        body {
            font-family: 'JetBrains Mono', 'Fira Code', 'Monospace', monospace;
            background: var(--bg);
            color: var(--text);
            min-height: 100vh;
            line-height: 1.5;
            font-size: 13px;
        }
        .header {
            display: flex; align-items: center; justify-content: space-between;
            padding: 12px 16px; border-bottom: 1px solid var(--border);
            position: sticky; top: 0; z-index: 100;
            background: var(--bg-elevated);
            flex-wrap: wrap; gap: 8px;
        }
        .logo { display: flex; align-items: center; gap: 10px; }
        .logo-icon {
            width: 32px; height: 32px; border-radius: 6px;
            background: linear-gradient(135deg, #00d4aa, #0066ff);
            display: flex; align-items: center; justify-content: center;
            font-weight: bold; color: #000; font-size: 14px;
        }
        .logo-text h1 { font-size: 16px; font-weight: 700; }
        .logo-text span { font-size: 10px; color: var(--text-dim); text-transform: uppercase; letter-spacing: 1px; }
        .status-badges { display: flex; gap: 8px; align-items: center; }
        .badge {
            padding: 4px 10px; border-radius: 12px; font-size: 10px; font-weight: 600;
            text-transform: uppercase; letter-spacing: 0.5px;
            display: flex; align-items: center; gap: 6px;
        }
        .badge::before { content: ""; width: 6px; height: 6px; border-radius: 50%; }
        .badge.ok { background: var(--accent-dim); color: var(--accent); }
        .badge.ok::before { background: var(--accent); }
        .badge.warn { background: #fbbf2433; color: #fbbf24; }
        .badge.warn::before { background: #fbbf24; }
        .badge.danger { background: #ef444433; color: #ef4444; }
        .badge.danger::before { background: #ef4444; }
        .badge.stub { background: #ff666633; color: #ff6666; }
        .badge.stub::before { background: #ff6666; }
        .container { padding: 16px; max-width: 100%; }
        .grid { display: grid; grid-template-columns: 1fr; gap: 12px; }
        @media (min-width: 640px) { .grid { grid-template-columns: repeat(2, 1fr); } }
        @media (min-width: 1024px) { .grid { grid-template-columns: repeat(3, 1fr); } }
        @media (min-width: 1440px) { .grid { grid-template-columns: repeat(4, 1fr); } }
        .card {
            background: var(--bg-elevated); border: 1px solid var(--border);
            border-radius: 8px; padding: 14px;
            transition: border-color 0.2s;
        }
        .card:hover { border-color: var(--accent-dim); }
        .card-header { display: flex; justify-content: space-between; align-items: center; margin-bottom: 10px; }
        .card-title { font-size: 11px; font-weight: 600; text-transform: uppercase; letter-spacing: 0.5px; color: var(--accent); }
        .card-source { font-size: 9px; color: var(--text-dim); font-family: monospace; }
        .card-source.real { color: var(--success); }
        .card-source.demo { color: var(--warning); }
        .card-source.stub { color: var(--danger); }
        .metric { display: flex; justify-content: space-between; padding: 6px 0; border-bottom: 1px solid var(--border); }
        .metric:last-child { border-bottom: none; }
        .metric-label { color: var(--text-dim); }
        .metric-value { color: var(--text); font-weight: 500; font-family: monospace; }
        .metric-value.warn { color: var(--warning); }
        .metric-value.error { color: var(--danger); }
        .metric-value.ok { color: var(--success); }
        .metric-value.stub { color: #ff6666; }
        .status-list { display: flex; flex-direction: column; gap: 4px; }
        .status-item { display: flex; justify-content: space-between; padding: 4px 0; font-size: 12px; }
        .status-item .label { color: var(--text-dim); }
        .status-item .value { font-weight: 500; font-family: monospace; }
        .progress-bar { height: 4px; background: var(--border); border-radius: 2px; overflow: hidden; margin: 8px 0; }
        .progress-fill { height: 100%; border-radius: 2px; transition: width 0.3s; }
        .progress-fill.critical { background: var(--danger); }
        .progress-fill.high { background: var(--warning); }
        .progress-fill.medium { background: var(--info); }
        .progress-fill.low { background: var(--success); }
        .demo-banner {
            background: #ffaa0022; border: 1px solid #ffaa0044; color: #ffaa00;
            padding: 8px 12px; border-radius: 6px; margin-bottom: 16px;
            font-size: 12px; display: flex; align-items: center; gap: 8px;
        }
        .demo-banner::before { content: "⚠"; font-size: 14px; }
        .section-divider { height: 1px; background: var(--border); margin: 16px 0; }
        .footer { text-align: center; padding: 20px; color: var(--text-dim); font-size: 11px; border-top: 1px solid var(--border); margin-top: 20px; }
        .incident-card { border-left: 3px solid var(--warning); padding-left: 10px; margin: 8px 0; }
        .incident-card.critical { border-color: var(--danger); }
        .incident-card.major { border-color: var(--warning); }
        .incident-card.moderate { border-color: var(--info); }
        .ai-response-card { border-left: 3px solid var(--purple); padding-left: 10px; margin: 8px 0; }
        .recommendation { background: var(--accent-dim); border: 1px solid var(--accent); border-radius: 4px; padding: 8px; margin: 4px 0; font-size: 11px; }
        .recommendation.high { border-color: var(--danger); background: #ef444422; }
        .recommendation.medium { border-color: var(--warning); background: #fbbf2422; }
        .recommendation.low { border-color: var(--info); background: #3b82f622; }
        .collapsible { cursor: pointer; user-select: none; }
        .collapsible .chevron { transition: transform 0.2s; display: inline-block; margin-right: 8px; }
        .collapsible.collapsed .chevron { transform: rotate(-90deg); }
        .collapsible-content { overflow: hidden; transition: max-height 0.3s ease; }
        .collapsible.collapsed + .collapsible-content { max-height: 0; }
    </style>
</head>
<body>
    <header class="header">
        <div class="logo">
            <div class="logo-icon">MF</div>
            <div class="logo-text">
                <h1>MexiFLOW Industrial</h1>
                <span>Operator Control Center</span>
            </div>
        </div>
        <div class="status-badges">
            <span id="uptimeBadge" class="badge ok">Uptime: 00:00:00</span>
            <span id="dbBadge" class="badge stub">DB: STUB</span>
            <span id="fcFlowBadge" class="badge stub">FC_FLOW: STUB</span>
            <span id="peuBadge" class="badge stub">PEU: STUB</span>
        </div>
    </header>

    <div class="container">
        <div class="demo-banner">
            <strong>DEMO MODE</strong> — Data labeled <code>[DEMO]</code> is simulated. Real integrations show <span class="card-source real">REAL</span> source.
        </div>

        <div class="grid">
            <!-- Industrial Overview -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Industrial Overview</span>
                    <span id="overviewSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Facilities</span><span id="ovFacilities" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Total Assets</span><span id="ovAssets" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Active Events</span><span id="ovEvents" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Open Incidents</span><span id="ovIncidents" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Pending AI Analyses</span><span id="ovAI" class="metric-value">0</span></div>
            </div>

            <!-- Facilities -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Facilities</span>
                    <span id="facSource" class="card-source demo">DEMO</span>
                </div>
                <div id="facilitiesList" class="status-list">
                    <div class="status-item"><span class="label">No facilities</span><span class="value">—</span></div>
                </div>
            </div>

            <!-- Asset Registry -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Asset Registry</span>
                    <span id="assetSource" class="card-source demo">DEMO</span>
                </div>
                <div id="assetSummary" class="status-list">
                    <div class="status-item"><span class="label">Equipment</span><span class="value" id="assetEquip">0</span></div>
                    <div class="status-item"><span class="label">Sensors</span><span class="value" id="assetSensors">0</span></div>
                    <div class="status-item"><span class="label">Controllers</span><span class="value" id="assetCtrl">0</span></div>
                    <div class="status-item"><span class="label">Comm Endpoints</span><span class="value" id="assetComm">0</span></div>
                </div>
            </div>

            <!-- Live Telemetry -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Live Telemetry</span>
                    <span id="telSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Stale Points</span><span id="telStale" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Last Update</span><span id="telLastUpdate" class="metric-value">—</span></div>
                <div id="staleDetails" class="status-list" style="max-height: 100px; overflow-y: auto;"></div>
            </div>

            <!-- Events & Alarms -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Events & Alarms</span>
                    <span id="evtSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Total Active</span><span id="evtTotal" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Critical</span><span id="evtCritical" class="metric-value error">0</span></div>
                <div class="metric"><span class="metric-label">High</span><span id="evtHigh" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Medium</span><span id="evtMedium" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Low/Info</span><span id="evtLow" class="metric-value ok">0</span></div>
            </div>

            <!-- Incident Management -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Incident Management</span>
                    <span id="incSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Open</span><span id="incOpen" class="metric-value warn">0</span></div>
                <div class="metric"><span class="metric-label">Investigating</span><span id="incInvestigating" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Contained</span><span id="incContained" class="metric-value ok">0</span></div>
                <div class="metric"><span class="metric-label">Resolved</span><span id="incResolved" class="metric-value ok">0</span></div>
                <div id="incidentsList" class="status-list" style="max-height: 150px; overflow-y: auto;"></div>
            </div>

            <!-- AI Specialist Desk -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">AI Specialist Desk</span>
                    <span id="aiSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Pending Analyses</span><span id="aiPending" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Completed (Recent)</span><span id="aiCompleted" class="metric-value">0</span></div>
                <div id="aiAnalysesList" class="status-list" style="max-height: 150px; overflow-y: auto;"></div>
            </div>

            <!-- Recommendations & Evidence -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Recommendations & Evidence</span>
                    <span id="recSource" class="card-source demo">DEMO</span>
                </div>
                <div id="recommendationsList" style="max-height: 200px; overflow-y: auto;"></div>
            </div>

            <!-- Integration Health -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Integration Health</span>
                    <span id="intSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">FC_FLOW MESH</span><span id="intFCFlow" class="metric-value stub">STUB</span></div>
                <div class="metric"><span class="metric-label">Sovereign PEU</span><span id="intPEU" class="metric-value stub">STUB</span></div>
                <div class="metric"><span class="metric-label">Protected Execution</span><span id="intProtected" class="metric-value stub">DISABLED</span></div>
            </div>

            <!-- Audit History -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Recent Audit</span>
                    <span id="auditSource" class="card-source real">REAL</span>
                </div>
                <div id="auditList" class="status-list" style="max-height: 150px; overflow-y: auto;"></div>
            </div>
        </div>
    </div>

    <footer class="footer">
        <div>MexiFLOW Industrial — Mission 001 Foundation Forge</div>
        <div>AI assists; the operator commands. | Sovereign PEU | FC_FLOW MESH</div>
        <div>Branch: mission/001-foundation | Build: Local Development</div>
    </footer>

    <script>
        // ─── Configuration ───
        const API_BASE = '/api/v1';
        const REFRESH_INTERVAL = 3000;

        // ─── State ───
        let connected = true;

        // ─── DOM Helpers ───
        const $ = (sel, ctx = document) => ctx.querySelector(sel);
        const $$ = (sel, ctx = document) => [...ctx.querySelectorAll(sel)];

        function formatUptime(seconds) {
            const h = Math.floor(seconds / 3600).toString().padStart(2, '0');
            const m = Math.floor((seconds % 3600) / 60).toString().padStart(2, '0');
            const s = Math.floor(seconds % 60).toString().padStart(2, '0');
            return `${h}:${m}:${s}`;
        }

        function formatTime(isoString) {
            if (!isoString) return '—';
            try {
                return new Date(isoString).toLocaleTimeString();
            } catch { return isoString; }
        }

        // ─── Data Fetching ───
        async function fetchIndustrialStatus() {
            try {
                const resp = await fetch('/api/industrial/status', { cache: 'no-store' });
                if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
                return await resp.json();
            } catch (err) {
                console.error('Fetch failed:', err);
                return null;
            }
        }

        // ─── Render Functions ───
        function updateOverview(data) {
            if (!data) return;
            document.getElementById('ovFacilities').textContent = data.facilities?.length || 0;
            document.getElementById('ovAssets').textContent = data.assets?.total || 0;
            document.getElementById('ovEvents').textContent = data.events?.total_active || 0;
            document.getElementById('ovIncidents').textContent = data.incidents?.total_open || 0;
            document.getElementById('ovAI').textContent = data.ai?.pending_analyses || 0;
        }

        function updateFacilities(data) {
            if (!data?.facilities) return;
            const container = document.getElementById('facilitiesList');
            container.innerHTML = data.facilities.map(f => `
                <div class="status-item">
                    <span class="label">${f.code} — ${f.name}</span>
                    <span class="value ${f.status === 'operational' ? 'ok' : 'warn'}">${f.status}</span>
                </div>
            `).join('');
        }

        function updateAssets(data) {
            if (!data?.assets) return;
            const byType = data.assets.by_type || {};
            document.getElementById('assetEquip').textContent = byType.equipment || 0;
            document.getElementById('assetSensors').textContent = byType.sensor || 0;
            document.getElementById('assetCtrl').textContent = byType.controller || 0;
            document.getElementById('assetComm').textContent = byType.comm_endpoint || 0;
        }

        function updateTelemetry(data) {
            if (!data?.telemetry) return;
            document.getElementById('telStale').textContent = data.telemetry.stale_points || 0;
            document.getElementById('telLastUpdate').textContent = formatTime(data.timestamp);
            
            const container = document.getElementById('staleDetails');
            const stale = data.telemetry.stale_details || [];
            container.innerHTML = stale.length ? stale.map(s => `
                <div class="status-item">
                    <span class="label">${s.name}</span>
                    <span class="value warn">STALE</span>
                </div>
            `).join('') : '<div class="status-item"><span class="label">No stale points</span><span class="value ok">—</span></div>';
        }

        function updateEvents(data) {
            if (!data?.events) return;
            const e = data.events;
            document.getElementById('evtTotal').textContent = e.total_active || 0;
            document.getElementById('evtCritical').textContent = e.by_severity?.CRITICAL || 0;
            document.getElementById('evtHigh').textContent = e.by_severity?.HIGH || 0;
            document.getElementById('evtMedium').textContent = e.by_severity?.MEDIUM || 0;
            document.getElementById('evtLow').textContent = (e.by_severity?.LOW || 0) + (e.by_severity?.INFO || 0);
        }

        function updateIncidents(data) {
            if (!data?.incidents) return;
            const i = data.incidents;
            document.getElementById('incOpen').textContent = i.by_status?.OPEN || 0;
            document.getElementById('incInvestigating').textContent = i.by_status?.INVESTIGATING || 0;
            document.getElementById('incContained').textContent = i.by_status?.CONTAINED || 0;
            document.getElementById('incResolved').textContent = i.by_status?.RESOLVED || 0;
            
            // We'd need incident details from the API for the list
        }

        function updateAI(data) {
            if (!data?.ai) return;
            document.getElementById('aiPending').textContent = data.ai.pending_analyses || 0;
            document.getElementById('aiCompleted').textContent = data.ai.recent_responses?.length || 0;
            
            const container = document.getElementById('aiAnalysesList');
            const analyses = data.ai.analyses || [];
            container.innerHTML = analyses.map(a => `
                <div class="status-item">
                    <span class="label">${a.trigger_type} (${a.priority})</span>
                    <span class="value ${a.status === 'IN_PROGRESS' ? 'warn' : 'ok'}">${a.status}</span>
                </div>
            `).join('') || '<div class="status-item"><span class="label">No pending analyses</span><span class="value ok">—</span></div>';
            
            // Render recommendations from recent responses
            const responses = data.ai.recent_responses || [];
            const recContainer = document.getElementById('recommendationsList');
            let recHtml = '';
            for (const r of responses.slice(0, 5)) {
                if (r.recommendations && r.recommendations.length) {
                    for (const rec of r.recommendations.slice(0, 3)) {
                        const risk = rec.risk_level || 'LOW';
                        recHtml += `
                            <div class="recommendation ${risk.toLowerCase()}">
                                <strong>${rec.action}</strong> on ${rec.target} [${risk}]
                                <br><small>${rec.description}</small>
                                ${rec.evidence_refs?.length ? `<br><small>Evidence: ${rec.evidence_refs.join(', ')}</small>` : ''}
                            </div>
                        `;
                    }
                }
            }
            recContainer.innerHTML = recHtml || '<div class="status-item"><span class="label">No recent recommendations</span></div>';
        }

        function updateIntegrations(data) {
            if (!data?.integrations) return;
            const i = data.integrations;
            document.getElementById('intFCFlow').textContent = i.fc_flow?.status || 'UNKNOWN';
            document.getElementById('intPEU').textContent = i.peu?.status || 'UNKNOWN';
            document.getElementById('intProtected').textContent = i.peu?.protected_execution ? 'ENABLED' : 'DISABLED';
            
            document.getElementById('intFCFlow').className = 'metric-value ' + (i.fc_flow?.available ? 'ok' : 'stub');
            document.getElementById('intPEU').className = 'metric-value ' + (i.peu?.available ? 'ok' : 'stub');
            document.getElementById('intProtected').className = 'metric-value ' + (i.peu?.protected_execution ? 'ok' : 'stub');
        }

        function updateAudit(data) {
            // Audit would come from a separate endpoint
            const container = document.getElementById('auditList');
            container.innerHTML = '<div class="status-item"><span class="label">Audit data from /api/audit</span><span class="value">—</span></div>';
        }

        function updateBadges(data) {
            if (!data) return;
            document.getElementById('uptimeBadge').textContent = `Uptime: ${formatUptime(data.uptime_seconds || 0)}`;
            document.getElementById('dbBadge').textContent = 'DB: ' + (data.database?.status === 'healthy' ? 'HEALTHY' : 'STUB');
            document.getElementById('dbBadge').className = 'badge ' + (data.database?.status === 'healthy' ? 'ok' : 'stub');
            document.getElementById('fcFlowBadge').textContent = 'FC_FLOW: ' + (data.integrations?.fc_flow?.available ? 'CONNECTED' : 'STUB');
            document.getElementById('fcFlowBadge').className = 'badge ' + (data.integrations?.fc_flow?.available ? 'ok' : 'stub');
            document.getElementById('peuBadge').textContent = 'PEU: ' + (data.integrations?.peu?.available ? 'CONNECTED' : 'STUB');
            document.getElementById('peuBadge').className = 'badge ' + (data.integrations?.peu?.available ? 'ok' : 'stub');
        }

        // ─── Main Refresh ───
        async function refresh() {
            const data = await fetchIndustrialStatus();
            if (data) {
                updateBadges(data);
                updateOverview(data);
                updateFacilities(data);
                updateAssets(data);
                updateTelemetry(data);
                updateEvents(data);
                updateIncidents(data);
                updateAI(data);
                updateIntegrations(data);
                updateAudit(data);
                connected = true;
            } else {
                connected = false;
            }
        }

        // ─── Auto-refresh ───
        let refreshTimer = null;
        function startRefresh() {
            refresh();
            refreshTimer = setInterval(refresh, REFRESH_INTERVAL);
        }
        function stopRefresh() {
            if (refreshTimer) clearInterval(refreshTimer);
        }

        document.addEventListener('visibilitychange', () => {
            if (document.hidden) stopRefresh();
            else startRefresh();
        });

        window.addEventListener('beforeunload', stopRefresh);

        // ─── Init ───
        startRefresh();
    </script>
</body>
</html>'''


def create_dashboard_app(repo_root: Path) -> IndustrialDashboard:
    """Create dashboard instance."""
    return IndustrialDashboard(repo_root)


# ─── HTTP Handler ───

class IndustrialDashboardHandler(BaseHTTPRequestHandler):
    """HTTP handler for industrial dashboard."""
    
    dashboard: Optional[IndustrialDashboard] = None
    
    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path
        
        if path == "/" or path == "/index.html":
            self.serve_dashboard()
        elif path == "/api/industrial/status":
            self.serve_industrial_status()
        elif path == "/api/health":
            self.serve_health()
        else:
            self.send_error(404)
    
    def serve_dashboard(self):
        html = self.dashboard.get_dashboard_html()
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.wfile.write(html.encode())
    
    async def _collect_status(self):
        """Collect status asynchronously."""
        if self.dashboard:
            return await self.dashboard.collect_industrial_status()
        return {}
    
    def serve_industrial_status(self):
        # Run async collection
        loop = asyncio.new_event_loop()
        asyncio.set_event_loop(loop)
        try:
            data = loop.run_until_complete(self._collect_status())
        finally:
            loop.close()
        
        self.send_response(200)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.wfile.write(json.dumps(data, default=str).encode())
    
    def serve_health(self):
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps({
            "status": "healthy",
            "service": "MexiFLOW Industrial Dashboard",
        }).encode())


def run_dashboard_server(host: str = "0.0.0.0", port: int = 8080, repo_root: Optional[Path] = None):
    """Run the industrial dashboard server."""
    if repo_root is None:
        repo_root = Path.cwd()
    
    dashboard = IndustrialDashboard(repo_root)
    IndustrialDashboardHandler.dashboard = dashboard
    
    server = HTTPServer((host, port), IndustrialDashboardHandler)
    
    print(f"MexiFLOW Industrial Dashboard starting on http://{host}:{port}")
    print(f"Repository: {repo_root}")
    
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down...")
    finally:
        server.server_close()


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="MexiFLOW Industrial Dashboard")
    parser.add_argument("--host", default="0.0.0.0")
    parser.add_argument("--port", type=int, default=8080)
    parser.add_argument("--repo-root", type=Path, default=Path.cwd())
    args = parser.parse_args()
    
    run_dashboard_server(args.host, args.port, args.repo_root)