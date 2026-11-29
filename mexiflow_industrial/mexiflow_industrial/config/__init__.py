"""MexiFLOW Industrial — Configuration Management"""

from __future__ import annotations

import os
from pathlib import Path
from typing import Any, Optional
from dataclasses import dataclass, field
from functools import lru_cache

try:
    import yaml
    HAS_YAML = True
except ImportError:
    HAS_YAML = False


@dataclass
class DatabaseConfig:
    """Database connection configuration."""
    # SQLite for development, PostgreSQL for production
    url: str = "sqlite+aiosqlite:///./data/mexiflow.db"
    echo: bool = False
    pool_size: int = 5
    max_overflow: int = 10
    pool_timeout: int = 30


@dataclass
class APIConfig:
    """API server configuration."""
    host: str = "0.0.0.0"
    port: int = 8081
    workers: int = 1
    reload: bool = False
    cors_origins: list[str] = field(default_factory=lambda: ["*"])
    api_prefix: str = "/api/v1"


@dataclass
class SecurityConfig:
    """Security and authentication configuration."""
    secret_key: str = "dev-secret-change-in-production"
    algorithm: str = "HS256"
    access_token_expire_minutes: int = 240  # 4 hours
    refresh_token_expire_days: int = 30
    password_min_length: int = 12
    require_mfa_for_roles: list[str] = field(default_factory=lambda: ["ADMIN", "SUPERVISOR"])
    session_idle_timeout_minutes: int = 240
    max_failed_login_attempts: int = 5
    lockout_duration_minutes: int = 15


@dataclass
class LoggingConfig:
    """Structured logging configuration."""
    level: str = "INFO"
    format: str = "json"  # json or text
    output: str = "stdout"  # stdout, file, both
    file_path: Optional[str] = "./logs/mexiflow.log"
    max_file_size_mb: int = 100
    backup_count: int = 5
    include_trace_id: bool = True


@dataclass
class TelemetryConfig:
    """Telemetry ingestion configuration."""
    batch_size: int = 100
    flush_interval_seconds: float = 1.0
    max_queue_size: int = 10000
    validation_strict: bool = True
    clock_skew_tolerance_seconds: int = 300
    stale_data_threshold_days: int = 30
    duplicate_window_ms: int = 100


@dataclass
class EventConfig:
    """Event detection and correlation configuration."""
    threshold_evaluation_enabled: bool = True
    rate_of_change_window_seconds: int = 60
    rate_of_change_min_samples: int = 3
    bad_quality_consecutive_threshold: int = 3
    comm_lost_multiplier: float = 2.0
    correlation_time_window_seconds: int = 300
    correlation_min_events: int = 2


@dataclass
class AIConfig:
    """AI orchestration configuration."""
    enabled: bool = True
    default_timeout_seconds: int = 120
    max_concurrent_requests: int = 10
    provider_fallback_enabled: bool = True
    dual_agent_challenge_enabled: bool = True
    evidence_required: bool = True
    confidence_threshold: float = 0.5


@dataclass
class FCFlowConfig:
    """FC_FLOW MESH integration configuration (adapter boundary)."""
    enabled: bool = False  # Disabled until real integration available
    mesh_endpoint: str = ""
    auth_token: str = ""
    timeout_seconds: int = 30
    retry_attempts: int = 3


@dataclass
class PEUConfig:
    """Sovereign PEU integration configuration (adapter boundary)."""
    enabled: bool = False  # Disabled until real integration available
    peu_endpoint: str = ""
    client_id: str = ""
    client_secret: str = ""
    timeout_seconds: int = 30
    protected_execution_enabled: bool = False  # NEVER enable without real PEU


@dataclass
class DashboardConfig:
    """Operator dashboard configuration."""
    enabled: bool = True
    host: str = "0.0.0.0"
    port: int = 8080
    auto_refresh_seconds: int = 3
    demo_mode: bool = True


@dataclass
class MexiFlowConfig:
    """Root configuration container."""
    app_name: str = "MexiFLOW Industrial"
    app_version: str = "0.1.0-mission001"
    environment: str = "development"  # development, staging, production
    debug: bool = True
    
    database: DatabaseConfig = field(default_factory=DatabaseConfig)
    api: APIConfig = field(default_factory=APIConfig)
    security: SecurityConfig = field(default_factory=SecurityConfig)
    logging: LoggingConfig = field(default_factory=LoggingConfig)
    telemetry: TelemetryConfig = field(default_factory=TelemetryConfig)
    events: EventConfig = field(default_factory=EventConfig)
    ai: AIConfig = field(default_factory=AIConfig)
    fc_flow: FCFlowConfig = field(default_factory=FCFlowConfig)
    peu: PEUConfig = field(default_factory=PEUConfig)
    dashboard: DashboardConfig = field(default_factory=DashboardConfig)
    
    # Data directories
    data_dir: Path = field(default_factory=lambda: Path("./data"))
    logs_dir: Path = field(default_factory=lambda: Path("./logs"))
    
    def __post_init__(self):
        """Ensure directories exist."""
        self.data_dir.mkdir(parents=True, exist_ok=True)
        self.logs_dir.mkdir(parents=True, exist_ok=True)


def _get_env(key: str, default: Any = None, cast: type = str) -> Any:
    """Get environment variable with type casting."""
    value = os.getenv(key)
    if value is None:
        return default
    if cast == bool:
        return value.lower() in ("true", "1", "yes", "on")
    if cast == int:
        return int(value)
    if cast == float:
        return float(value)
    if cast == list:
        return [v.strip() for v in value.split(",") if v.strip()]
    return value


def load_config_from_env(config: MexiFlowConfig) -> MexiFlowConfig:
    """Override config with environment variables."""
    # App
    config.environment = _get_env("MEXIFLOW_ENV", config.environment)
    config.debug = _get_env("MEXIFLOW_DEBUG", config.debug, bool)
    
    # Database
    config.database.url = _get_env("MEXIFLOW_DATABASE_URL", config.database.url)
    config.database.echo = _get_env("MEXIFLOW_DB_ECHO", config.database.echo, bool)
    
    # API
    config.api.host = _get_env("MEXIFLOW_API_HOST", config.api.host)
    config.api.port = _get_env("MEXIFLOW_API_PORT", config.api.port, int)
    config.api.cors_origins = _get_env("MEXIFLOW_CORS_ORIGINS", config.api.cors_origins, list)
    
    # Security
    config.security.secret_key = _get_env("MEXIFLOW_SECRET_KEY", config.security.secret_key)
    config.security.access_token_expire_minutes = _get_env("MEXIFLOW_TOKEN_EXPIRE", config.security.access_token_expire_minutes, int)
    
    # Logging
    config.logging.level = _get_env("MEXIFLOW_LOG_LEVEL", config.logging.level)
    config.logging.format = _get_env("MEXIFLOW_LOG_FORMAT", config.logging.format)
    config.logging.output = _get_env("MEXIFLOW_LOG_OUTPUT", config.logging.output)
    
    # Telemetry
    config.telemetry.validation_strict = _get_env("MEXIFLOW_TELEMETRY_STRICT", config.telemetry.validation_strict, bool)
    
    # AI
    config.ai.enabled = _get_env("MEXIFLOW_AI_ENABLED", config.ai.enabled, bool)
    config.ai.dual_agent_challenge_enabled = _get_env("MEXIFLOW_DUAL_AGENT", config.ai.dual_agent_challenge_enabled, bool)
    
    # FC_FLOW
    config.fc_flow.enabled = _get_env("MEXIFLOW_FC_FLOW_ENABLED", config.fc_flow.enabled, bool)
    config.fc_flow.mesh_endpoint = _get_env("MEXIFLOW_FC_FLOW_ENDPOINT", config.fc_flow.mesh_endpoint)
    
    # PEU
    config.peu.enabled = _get_env("MEXIFLOW_PEU_ENABLED", config.peu.enabled, bool)
    config.peu.peu_endpoint = _get_env("MEXIFLOW_PEU_ENDPOINT", config.peu.peu_endpoint)
    config.peu.protected_execution_enabled = _get_env("MEXIFLOW_PROTECTED_EXEC", config.peu.protected_execution_enabled, bool)
    
    # Dashboard
    config.dashboard.enabled = _get_env("MEXIFLOW_DASHBOARD_ENABLED", config.dashboard.enabled, bool)
    config.dashboard.port = _get_env("MEXIFLOW_DASHBOARD_PORT", config.dashboard.port, int)
    config.dashboard.demo_mode = _get_env("MEXIFLOW_DEMO_MODE", config.dashboard.demo_mode, bool)
    
    return config


def load_config_from_yaml(config: MexiFlowConfig, path: Path) -> MexiFlowConfig:
    """Load configuration from YAML file (optional)."""
    if not HAS_YAML:
        return config
    if not path.exists():
        return config
    
    with open(path, "r") as f:
        data = yaml.safe_load(f) or {}
    
    # Recursive update would be better but keeping simple for now
    if "database" in data:
        for k, v in data["database"].items():
            if hasattr(config.database, k):
                setattr(config.database, k, v)
    if "api" in data:
        for k, v in data["api"].items():
            if hasattr(config.api, k):
                setattr(config.api, k, v)
    if "security" in data:
        for k, v in data["security"].items():
            if hasattr(config.security, k):
                setattr(config.security, k, v)
    if "logging" in data:
        for k, v in data["logging"].items():
            if hasattr(config.logging, k):
                setattr(config.logging, k, v)
    if "telemetry" in data:
        for k, v in data["telemetry"].items():
            if hasattr(config.telemetry, k):
                setattr(config.telemetry, k, v)
    if "events" in data:
        for k, v in data["events"].items():
            if hasattr(config.events, k):
                setattr(config.events, k, v)
    if "ai" in data:
        for k, v in data["ai"].items():
            if hasattr(config.ai, k):
                setattr(config.ai, k, v)
    if "fc_flow" in data:
        for k, v in data["fc_flow"].items():
            if hasattr(config.fc_flow, k):
                setattr(config.fc_flow, k, v)
    if "peu" in data:
        for k, v in data["peu"].items():
            if hasattr(config.peu, k):
                setattr(config.peu, k, v)
    if "dashboard" in data:
        for k, v in data["dashboard"].items():
            if hasattr(config.dashboard, k):
                setattr(config.dashboard, k, v)
    
    return config


@lru_cache(maxsize=1)
def get_config() -> MexiFlowConfig:
    """Get singleton configuration instance."""
    config = MexiFlowConfig()
    
    # Load from YAML if present
    yaml_path = Path("./config/mexiflow.yaml")
    if yaml_path.exists():
        config = load_config_from_yaml(config, yaml_path)
    
    # Override with environment variables (highest priority)
    config = load_config_from_env(config)
    
    return config


def reset_config_cache() -> None:
    """Reset configuration cache (for testing)."""
    get_config.cache_clear()


# Export for convenience
__all__ = [
    "MexiFlowConfig",
    "DatabaseConfig",
    "APIConfig",
    "SecurityConfig",
    "LoggingConfig",
    "TelemetryConfig",
    "EventConfig",
    "AIConfig",
    "FCFlowConfig",
    "PEUConfig",
    "DashboardConfig",
    "get_config",
    "reset_config_cache",
]