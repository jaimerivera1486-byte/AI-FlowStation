"""
Sovereign PEU — FlowStation Bridge
===================================
Provides controlled communication between FlowStation and Sovereign PEU.
PEU comes first — FlowStation must not acquire PEU enforcement authority
merely because the systems are connected.

Interface: shared/ directory (pin, session, audit.log)
"""

from pathlib import Path
import json
import time
import threading
from typing import Optional, Dict, Any, List
from dataclasses import dataclass, field
from enum import Enum


class PEUStatus(Enum):
    UNKNOWN = "unknown"
    NOT_CONFIGURED = "not_configured"
    CONFIGURED = "configured"
    ACTIVE = "active"
    DEGRADED = "degraded"
    OFFLINE = "offline"


@dataclass
class PEUSession:
    """PEU session from shared/.session"""
    active: bool = False
    expires_at: float = 0
    session_id: str = ""
    permissions: List[str] = field(default_factory=list)
    
    @property
    def is_valid(self) -> bool:
        return self.active and time.time() < self.expires_at


@dataclass
class PEUAuditEntry:
    """Single audit log entry from shared/audit.log"""
    timestamp: float
    event_type: str
    details: Dict[str, Any]
    raw_line: str


class PEUBridge:
    """
    FlowStation → PEU communication bridge.
    
    PEU Authority Boundaries (non-negotiable):
    - PEU owns: evidence, verification, recovery, authority, enforcement
    - FlowStation owns: orchestration, workflows, automation, coordination
    - FlowStation MUST NOT acquire PEU enforcement authority
    - Communication only via shared/ directory interface
    """
    
    def __init__(self, repo_root: Path):
        self.repo_root = Path(repo_root).resolve()
        self.shared_dir = self.repo_root / "shared"
        self._lock = threading.Lock()
        self._cached_status: Optional[PEUStatus] = None
        self._cache_time = 0
        self.cache_ttl = 2.0  # seconds
        
        # Ensure shared directory exists
        self.shared_dir.mkdir(parents=True, exist_ok=True)
    
    # ─── Status & Health ───
    
    def get_status(self, force_refresh: bool = False) -> PEUStatus:
        """Get current PEU status from shared/ interface."""
        now = time.time()
        if not force_refresh and self._cached_status and (now - self._cache_time) < self.cache_ttl:
            return self._cached_status
        
        pin_file = self.shared_dir / ".pin"
        session_file = self.shared_dir / ".session"
        
        if pin_file.exists():
            try:
                session = self.get_session()
                if session.is_valid:
                    self._cached_status = PEUStatus.ACTIVE
                else:
                    self._cached_status = PEUStatus.CONFIGURED
            except Exception:
                self._cached_status = PEUStatus.CONFIGURED
        else:
            self._cached_status = PEUStatus.NOT_CONFIGURED
        
        self._cache_time = now
        return self._cached_status
    
    def get_session(self) -> PEUSession:
        """Read and parse PEU session from shared/.session"""
        session_file = self.shared_dir / ".session"
        if not session_file.exists():
            return PEUSession()
        
        try:
            data = json.loads(session_file.read_text())
            return PEUSession(
                active=data.get("active", False),
                expires_at=data.get("expires_at", 0),
                session_id=data.get("session_id", ""),
                permissions=data.get("permissions", [])
            )
        except Exception:
            return PEUSession()
    
    def is_peu_operational(self) -> bool:
        """Check if PEU is configured and has valid session."""
        return self.get_status() == PEUStatus.ACTIVE
    
    # ─── Evidence & Audit ───
    
    def get_audit_log(self, limit: int = 100) -> List[PEUAuditEntry]:
        """Read PEU audit log from shared/audit.log"""
        audit_file = self.shared_dir / "audit.log"
        if not audit_file.exists():
            return []
        
        entries = []
        try:
            lines = audit_file.read_text().strip().split("\n")
            for line in lines[-limit:]:
                if not line.strip():
                    continue
                try:
                    # Parse audit log format: timestamp|event_type|details_json
                    parts = line.split("|", 2)
                    if len(parts) >= 3:
                        entries.append(PEUAuditEntry(
                            timestamp=float(parts[0]),
                            event_type=parts[1],
                            details=json.loads(parts[2]),
                            raw_line=line
                        ))
                except Exception:
                    # Fallback for unstructured lines
                    entries.append(PEUAuditEntry(
                        timestamp=time.time(),
                        event_type="raw",
                        details={"line": line},
                        raw_line=line
                    ))
        except Exception:
            pass
        
        return entries
    
    def get_audit_count(self) -> int:
        """Get total audit entry count."""
        audit_file = self.shared_dir / "audit.log"
        if not audit_file.exists():
            return 0
        try:
            return len(audit_file.read_text().strip().split("\n"))
        except Exception:
            return 0
    
    # ─── PIN Management (Operator controlled) ───
    
    def read_pin(self) -> Optional[str]:
        """Read PIN from shared/.pin (Operator controlled)"""
        pin_file = self.shared_dir / ".pin"
        if pin_file.exists():
            return pin_file.read_text().strip()
        return None
    
    def write_pin(self, pin: str) -> bool:
        """Write PIN to shared/.pin (Operator only)"""
        try:
            pin_file = self.shared_dir / ".pin"
            pin_file.write_text(pin)
            return True
        except Exception:
            return False
    
    # ─── PEU Control Requests ───
    
    def request_verification(self, component: str, level: str = "L4") -> bool:
        """
        Request PEU to run verification on a component.
        PEU decides whether to execute — FlowStation only requests.
        """
        # Create verification request file in shared/
        request = {
            "type": "verification_request",
            "component": component,
            "level": level,
            "requested_by": "flowstation",
            "timestamp": time.time()
        }
        try:
            req_file = self.shared_dir / f"verification_req_{int(time.time()*1000)}.json"
            req_file.write_text(json.dumps(request))
            return True
        except Exception:
            return False
    
    def request_recovery(self, target: str, reason: str) -> bool:
        """
        Request PEU to initiate recovery for a target.
        PEU decides authorization — FlowStation only requests.
        """
        request = {
            "type": "recovery_request",
            "target": target,
            "reason": reason,
            "requested_by": "flowstation",
            "timestamp": time.time()
        }
        try:
            req_file = self.shared_dir / f"recovery_req_{int(time.time()*1000)}.json"
            req_file.write_text(json.dumps(request))
            return True
        except Exception:
            return False
    
    # ─── Monitoring ───
    
    def get_pipeline_state(self) -> Dict[str, Any]:
        """Read FlowStation pipeline state from shared/pipeline_state.json"""
        state_file = self.shared_dir / "pipeline_state.json"
        if state_file.exists():
            try:
                return json.loads(state_file.read_text())
            except Exception:
                pass
        return {}
    
    def update_pipeline_state(self, state: Dict[str, Any]) -> bool:
        """Update FlowStation pipeline state."""
        try:
            state_file = self.shared_dir / "pipeline_state.json"
            state_file.write_text(json.dumps(state, indent=2))
            return True
        except Exception:
            return False


# ─── Convenience Functions ───

def create_bridge(repo_root: Optional[Path] = None) -> PEUBridge:
    """Create PEU bridge with default repo root."""
    if repo_root is None:
        repo_root = Path(__file__).parent.parent.parent
    return PEUBridge(repo_root)


# ─── CLI for Testing ───

if __name__ == "__main__":
    import sys
    bridge = create_bridge()
    
    print("=== Sovereign PEU — FlowStation Bridge Status ===")
    print(f"PEU Status: {bridge.get_status().value}")
    print(f"Session: {bridge.get_session()}")
    print(f"PIN Configured: {bridge.read_pin() is not None}")
    print(f"Audit Entries: {bridge.get_audit_count()}")
    print(f"Operational: {bridge.is_peu_operational()}")
    
    # Show recent audit entries
    audit = bridge.get_audit_log(5)
    if audit:
        print("\nRecent Audit Entries:")
        for entry in audit:
            print(f"  [{entry.timestamp}] {entry.event_type}: {entry.details}")
