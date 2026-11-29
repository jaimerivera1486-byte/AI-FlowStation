"""MexiFLOW Industrial — FC_FLOW MESH Adapter Contract

Defines the integration interface for FC_FLOW MESH coordination and governance.
This is an ARCHITECTURAL CONTRACT - not an implementation.
The actual implementation will be provided when FC_FLOW MESH is operational.
"""

from __future__ import annotations

from abc import ABC, abstractmethod
from typing import Dict, List, Optional, Any
from dataclasses import dataclass, field
from datetime import datetime, timezone
from enum import Enum
import uuid

from mexiflow_industrial.core.logging import get_structured_logger


logger = get_structured_logger("integrations.fc_flow")


# ─── Data Models ───

class FCFlowOperation(str, Enum):
    """FC_FLOW operations that MexiFLOW may request."""
    VALIDATE_WORKFLOW = "validate_workflow"
    COORDINATE_EXECUTION = "coordinate_execution"
    REQUEST_RESOURCE = "request_resource"
    RELEASE_RESOURCE = "release_resource"
    REGISTER_COMPONENT = "register_component"
    HEARTBEAT = "heartbeat"
    STATUS_QUERY = "status_query"
    AUDIT_SYNC = "audit_sync"


class FCFlowResourceType(str, Enum):
    """Resource types managed by FC_FLOW."""
    COMPUTE = "compute"
    STORAGE = "storage"
    NETWORK = "network"
    LICENSE = "license"
    HARDWARE = "hardware"
    PERMISSION_LEASE = "permission_lease"


class ComponentStatus(str, Enum):
    """Component status in FC_FLOW mesh."""
    REGISTERED = "registered"
    ACTIVE = "active"
    IDLE = "idle"
    MAINTENANCE = "maintenance"
    ERROR = "error"
    UNREGISTERED = "unregistered"


@dataclass
class FCFlowComponent:
    """MexiFLOW component registration in FC_FLOW mesh."""
    component_id: str
    component_type: str  # mexiflow_api, mexiflow_dashboard, mexiflow_ai, etc.
    endpoint: str
    capabilities: List[str]
    metadata: Dict[str, Any] = field(default_factory=dict)
    status: ComponentStatus = ComponentStatus.REGISTERED
    registered_at: str = field(default_factory=lambda: datetime.now(timezone.utc).isoformat())
    last_heartbeat: Optional[str] = None


@dataclass
class FCFlowWorkflowValidation:
    """Workflow validation request/response."""
    workflow_id: str
    workflow_definition: Dict[str, Any]
    requested_by: str
    validation_result: Optional[Dict[str, Any]] = None
    validated_at: Optional[str] = None
    validator: Optional[str] = None


@dataclass
class FCFlowResourceRequest:
    """Resource coordination request."""
    request_id: str
    requester_id: str
    resource_type: FCFlowResourceType
    resource_spec: Dict[str, Any]
    duration_seconds: Optional[int] = None
    priority: int = 500
    granted: bool = False
    grant_id: Optional[str] = None
    granted_at: Optional[str] = None
    expires_at: Optional[str] = None


@dataclass
class FCFlowAuditEntry:
    """Audit entry for FC_FLOW synchronization."""
    entry_id: str
    source_component: str
    action: str
    resource_type: str
    resource_id: str
    details: Dict[str, Any]
    timestamp: str
    correlation_id: Optional[str] = None


# ─── Adapter Interface ───

class FCFlowAdapterInterface(ABC):
    """
    Abstract interface for FC_FLOW MESH integration.
    
    This is an ARCHITECTURAL CONTRACT. The actual implementation
    will be provided when FC_FLOW MESH is operational.
    
    All methods must be implemented by the real adapter.
    """
    
    @property
    @abstractmethod
    def is_available(self) -> bool:
        """Check if FC_FLOW MESH is available and connected."""
        pass
    
    @property
    @abstractmethod
    def mesh_status(self) -> Dict[str, Any]:
        """Get current mesh status."""
        pass
    
    # ─── Component Registration ───
    
    @abstractmethod
    async def register_component(self, component: FCFlowComponent) -> bool:
        """Register a MexiFLOW component in the mesh."""
        pass
    
    @abstractmethod
    async def unregister_component(self, component_id: str) -> bool:
        """Unregister a component from the mesh."""
        pass
    
    @abstractmethod
    async def update_component_status(
        self,
        component_id: str,
        status: ComponentStatus,
    ) -> bool:
        """Update component status in mesh."""
        pass
    
    @abstractmethod
    async def send_heartbeat(self, component_id: str) -> bool:
        """Send heartbeat for component."""
        pass
    
    # ─── Workflow Validation ───
    
    @abstractmethod
    async def validate_workflow(
        self,
        validation: FCFlowWorkflowValidation,
    ) -> FCFlowWorkflowValidation:
        """Submit workflow for FC_FLOW validation."""
        pass
    
    @abstractmethod
    async def get_workflow_validation(
        self,
        workflow_id: str,
    ) -> Optional[FCFlowWorkflowValidation]:
        """Get workflow validation result."""
        pass
    
    # ─── Resource Coordination ───
    
    @abstractmethod
    async def request_resource(
        self,
        request: FCFlowResourceRequest,
    ) -> FCFlowResourceRequest:
        """Request resource allocation from FC_FLOW."""
        pass
    
    @abstractmethod
    async def release_resource(self, grant_id: str) -> bool:
        """Release previously granted resource."""
        pass
    
    @abstractmethod
    async def get_resource_status(self, grant_id: str) -> Optional[FCFlowResourceRequest]:
        """Get status of resource grant."""
        pass
    
    # ─── Cross-Component Coordination ───
    
    @abstractmethod
    async def coordinate_execution(
        self,
        execution_plan: Dict[str, Any],
    ) -> Dict[str, Any]:
        """Coordinate multi-component execution."""
        pass
    
    @abstractmethod
    async def query_component_capability(
        self,
        component_type: str,
        capability: str,
    ) -> List[FCFlowComponent]:
        """Query components with specific capability."""
        pass
    
    # ─── Governance Status ───
    
    @abstractmethod
    async def get_governance_status(self) -> Dict[str, Any]:
        """Get current governance status from FC_FLOW."""
        pass
    
    @abstractmethod
    async def sync_audit_entries(
        self,
        entries: List[FCFlowAuditEntry],
    ) -> bool:
        """Synchronize audit entries with FC_FLOW."""
        pass
    
    @abstractmethod
    async def get_audit_entries(
        self,
        start_time: str,
        end_time: str,
        component_id: Optional[str] = None,
    ) -> List[FCFlowAuditEntry]:
        """Get audit entries from FC_FLOW."""
        pass


# ─── Stub Implementation (DEVELOPMENT ONLY) ───

class FCFlowStubAdapter(FCFlowAdapterInterface):
    """
    STUB IMPLEMENTATION - FOR DEVELOPMENT ONLY.
    
    This adapter returns simulated responses and logs all calls.
    It MUST NOT be used in production.
    REAL FC_FLOW INTEGRATION REQUIRES OPERATIONAL FC_FLOW MESH.
    """
    
    def __init__(self, config: Dict[str, Any]):
        self.config = config
        self._components: Dict[str, FCFlowComponent] = {}
        self._validations: Dict[str, FCFlowWorkflowValidation] = {}
        self._resources: Dict[str, FCFlowResourceRequest] = {}
        self._audit_entries: List[FCFlowAuditEntry] = []
        logger.warning("FC_FLOW STUB ADAPTER INITIALIZED - NOT FOR PRODUCTION USE")
    
    @property
    def is_available(self) -> bool:
        return self.config.get("enabled", False)
    
    @property
    def mesh_status(self) -> Dict[str, Any]:
        return {
            "status": "STUB - NOT CONNECTED",
            "components_registered": len(self._components),
            "pending_validations": len([v for v in self._validations.values() if v.validation_result is None]),
            "active_resources": len([r for r in self._resources.values() if r.granted]),
            "note": "This is a STUB adapter. Real FC_FLOW MESH not connected.",
        }
    
    async def register_component(self, component: FCFlowComponent) -> bool:
        logger.info("STUB: register_component", component_id=component.component_id)
        self._components[component.component_id] = component
        return True
    
    async def unregister_component(self, component_id: str) -> bool:
        logger.info("STUB: unregister_component", component_id=component_id)
        self._components.pop(component_id, None)
        return True
    
    async def update_component_status(
        self,
        component_id: str,
        status: ComponentStatus,
    ) -> bool:
        logger.info("STUB: update_component_status", component_id=component_id, status=status)
        if component_id in self._components:
            self._components[component_id].status = status
            return True
        return False
    
    async def send_heartbeat(self, component_id: str) -> bool:
        if component_id in self._components:
            self._components[component_id].last_heartbeat = datetime.now(timezone.utc).isoformat()
            return True
        return False
    
    async def validate_workflow(
        self,
        validation: FCFlowWorkflowValidation,
    ) -> FCFlowWorkflowValidation:
        logger.info("STUB: validate_workflow", workflow_id=validation.workflow_id)
        validation.validation_result = {
            "valid": True,
            "warnings": ["STUB validation - not real"],
            "validated_by": "FC_FLOW_STUB",
        }
        validation.validated_at = datetime.now(timezone.utc).isoformat()
        validation.validator = "STUB"
        self._validations[validation.workflow_id] = validation
        return validation
    
    async def get_workflow_validation(
        self,
        workflow_id: str,
    ) -> Optional[FCFlowWorkflowValidation]:
        return self._validations.get(workflow_id)
    
    async def request_resource(
        self,
        request: FCFlowResourceRequest,
    ) -> FCFlowResourceRequest:
        logger.info("STUB: request_resource", request_id=request.request_id)
        request.granted = True
        request.grant_id = f"GRANT-{uuid.uuid4().hex[:8]}"
        request.granted_at = datetime.now(timezone.utc).isoformat()
        if request.duration_seconds:
            from datetime import timedelta
            request.expires_at = (
                datetime.now(timezone.utc) + timedelta(seconds=request.duration_seconds)
            ).isoformat()
        self._resources[request.request_id] = request
        return request
    
    async def release_resource(self, grant_id: str) -> bool:
        logger.info("STUB: release_resource", grant_id=grant_id)
        for req in self._resources.values():
            if req.grant_id == grant_id:
                req.granted = False
                return True
        return False
    
    async def get_resource_status(self, grant_id: str) -> Optional[FCFlowResourceRequest]:
        for req in self._resources.values():
            if req.grant_id == grant_id:
                return req
        return None
    
    async def coordinate_execution(
        self,
        execution_plan: Dict[str, Any],
    ) -> Dict[str, Any]:
        logger.info("STUB: coordinate_execution", plan_keys=list(execution_plan.keys()))
        return {
            "coordination_id": f"COORD-{uuid.uuid4().hex[:8]}",
            "status": "COORDINATED_STUB",
            "note": "STUB coordination - not real",
        }
    
    async def query_component_capability(
        self,
        component_type: str,
        capability: str,
    ) -> List[FCFlowComponent]:
        return [
            c for c in self._components.values()
            if c.component_type == component_type and capability in c.capabilities
        ]
    
    async def get_governance_status(self) -> Dict[str, Any]:
        return {
            "authority": "STUB",
            "green_light": "SIMULATED",
            "fuel_status": "UNLIMITED_STUB",
            "note": "STUB governance - NO REAL AUTHORIZATION",
        }
    
    async def sync_audit_entries(
        self,
        entries: List[FCFlowAuditEntry],
    ) -> bool:
        logger.info("STUB: sync_audit_entries", count=len(entries))
        self._audit_entries.extend(entries)
        return True
    
    async def get_audit_entries(
        self,
        start_time: str,
        end_time: str,
        component_id: Optional[str] = None,
    ) -> List[FCFlowAuditEntry]:
        return [
            e for e in self._audit_entries
            if e.timestamp >= start_time and e.timestamp <= end_time
            and (component_id is None or e.source_component == component_id)
        ]


# ─── Factory ───

class FCFlowAdapter:
    """Factory for creating FC_FLOW adapter."""
    
    _instance: Optional[FCFlowAdapterInterface] = None
    
    @classmethod
    def get_adapter(cls) -> FCFlowAdapterInterface:
        """Get or create FC_FLOW adapter instance."""
        if cls._instance is None:
            config = get_config()
            fc_config = config.fc_flow
            
            if fc_config.enabled and fc_config.mesh_endpoint:
                # TODO: Implement real adapter when FC_FLOW MESH is available
                # from .fc_flow_real import FCFlowRealAdapter
                # cls._instance = FCFlowRealAdapter(fc_config)
                logger.warning("FC_FLOW real adapter not implemented, using STUB")
                cls._instance = FCFlowStubAdapter(fc_config.__dict__)
            else:
                cls._instance = FCFlowStubAdapter(fc_config.__dict__)
        
        return cls._instance
    
    @classmethod
    def reset(cls) -> None:
        """Reset adapter instance (for testing)."""
        cls._instance = None


# ─── Availability Check ───

async def check_fc_flow_availability() -> Dict[str, Any]:
    """Check FC_FLOW integration availability."""
    adapter = FCFlowAdapter.get_adapter()
    return {
        "available": adapter.is_available,
        "mesh_status": adapter.mesh_status,
        "adapter_type": type(adapter).__name__,
        "warning": "Using STUB adapter - no real FC_FLOW authorization" if isinstance(adapter, FCFlowStubAdapter) else None,
    }


# ─── Export ───

__all__ = [
    "FCFlowAdapterInterface",
    "FCFlowAdapter",
    "FCFlowComponent",
    "FCFlowWorkflowValidation",
    "FCFlowResourceRequest",
    "FCFlowAuditEntry",
    "FCFlowOperation",
    "FCFlowResourceType",
    "ComponentStatus",
    "FCFlowStubAdapter",
    "check_fc_flow_availability",
]