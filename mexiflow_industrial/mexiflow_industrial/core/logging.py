"""MexiFLOW Industrial — Structured Logging

JSON-structured logging with trace correlation, log levels, and multiple outputs.
"""

from __future__ import annotations

import json
import logging
import logging.handlers
import sys
import uuid
from contextvars import ContextVar
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Optional

from mexiflow_industrial.config import get_config, LoggingConfig


# ─── Context Variables for Trace Correlation ───

trace_id_var: ContextVar[Optional[str]] = ContextVar("trace_id", default=None)
span_id_var: ContextVar[Optional[str]] = ContextVar("span_id", default=None)
user_id_var: ContextVar[Optional[str]] = ContextVar("user_id", default=None)
facility_id_var: ContextVar[Optional[str]] = ContextVar("facility_id", default=None)


def get_trace_id() -> str:
    """Get or generate trace ID for current context."""
    tid = trace_id_var.get()
    if tid is None:
        tid = str(uuid.uuid4())[:8]
        trace_id_var.set(tid)
    return tid


def set_trace_id(trace_id: str) -> None:
    """Set trace ID for current context."""
    trace_id_var.set(trace_id)


def get_span_id() -> str:
    """Get or generate span ID for current context."""
    sid = span_id_var.get()
    if sid is None:
        sid = str(uuid.uuid4())[:8]
        span_id_var.set(sid)
    return sid


def set_span_id(span_id: str) -> None:
    """Set span ID for current context."""
    span_id_var.set(span_id)


def set_user_context(user_id: Optional[str] = None, facility_id: Optional[str] = None) -> None:
    """Set user and facility context for logging."""
    if user_id:
        user_id_var.set(user_id)
    if facility_id:
        facility_id_var.set(facility_id)


# ─── JSON Formatter ───

class JsonFormatter(logging.Formatter):
    """JSON log formatter with trace correlation."""
    
    def __init__(self, include_trace: bool = True):
        super().__init__()
        self.include_trace = include_trace
    
    def format(self, record: logging.LogRecord) -> str:
        log_data = {
            "timestamp": datetime.fromtimestamp(record.created, tz=timezone.utc).isoformat(),
            "level": record.levelname,
            "logger": record.name,
            "message": record.getMessage(),
            "module": record.module,
            "function": record.funcName,
            "line": record.lineno,
        }
        
        # Add trace correlation
        if self.include_trace:
            trace_id = trace_id_var.get()
            span_id = span_id_var.get()
            user_id = user_id_var.get()
            facility_id = facility_id_var.get()
            
            if trace_id:
                log_data["trace_id"] = trace_id
            if span_id:
                log_data["span_id"] = span_id
            if user_id:
                log_data["user_id"] = user_id
            if facility_id:
                log_data["facility_id"] = facility_id
        
        # Add extra fields from record
        extra_fields = {
            k: v for k, v in record.__dict__.items()
            if k not in {
                "name", "msg", "args", "created", "filename", "funcName",
                "levelname", "levelno", "lineno", "module", "msecs",
                "message", "name", "pathname", "process", "processName",
                "relativeCreated", "thread", "threadName", "exc_info",
                "exc_text", "stack_info", "getMessage"
            }
        }
        if extra_fields:
            log_data["extra"] = extra_fields
        
        # Add exception info if present
        if record.exc_info:
            log_data["exception"] = self.formatException(record.exc_info)
        
        return json.dumps(log_data, ensure_ascii=False, default=str)


class TextFormatter(logging.Formatter):
    """Human-readable text formatter with trace correlation."""
    
    def __init__(self, include_trace: bool = True):
        super().__init__(
            fmt="%(asctime)s | %(levelname)-8s | %(name)s | %(message)s",
            datefmt="%Y-%m-%d %H:%M:%S"
        )
        self.include_trace = include_trace
    
    def format(self, record: logging.LogRecord) -> str:
        # Add trace info to message if available
        if self.include_trace:
            trace_id = trace_id_var.get()
            span_id = span_id_var.get()
            if trace_id or span_id:
                trace_part = f"[{trace_id or '-'}"
                if span_id:
                    trace_part += f":{span_id}"
                trace_part += "] "
                record.msg = trace_part + str(record.msg)
        
        return super().format(record)


# ─── Logger Setup ───

def setup_logging(config: Optional[LoggingConfig] = None) -> logging.Logger:
    """Configure application logging."""
    if config is None:
        config = get_config().logging
    
    # Root logger
    root_logger = logging.getLogger()
    root_logger.setLevel(getattr(logging, config.level.upper(), logging.INFO))
    
    # Clear existing handlers
    root_logger.handlers.clear()
    
    # Choose formatter
    if config.format.lower() == "json":
        formatter = JsonFormatter(include_trace=config.include_trace_id)
    else:
        formatter = TextFormatter(include_trace=config.include_trace_id)
    
    # Console handler
    if config.output in ("stdout", "both"):
        console_handler = logging.StreamHandler(sys.stdout)
        console_handler.setFormatter(formatter)
        root_logger.addHandler(console_handler)
    
    # File handler
    if config.output in ("file", "both") and config.file_path:
        log_path = Path(config.file_path)
        log_path.parent.mkdir(parents=True, exist_ok=True)
        
        file_handler = logging.handlers.RotatingFileHandler(
            log_path,
            maxBytes=config.max_file_size_mb * 1024 * 1024,
            backupCount=config.backup_count,
            encoding="utf-8",
        )
        file_handler.setFormatter(formatter)
        root_logger.addHandler(file_handler)
    
    # Reduce noise from third-party libraries
    logging.getLogger("sqlalchemy.engine").setLevel(logging.WARNING)
    logging.getLogger("sqlalchemy.pool").setLevel(logging.WARNING)
    logging.getLogger("uvicorn.access").setLevel(logging.WARNING)
    logging.getLogger("httpx").setLevel(logging.WARNING)
    
    # Return application logger
    return logging.getLogger("mexiflow")


def get_logger(name: str) -> logging.Logger:
    """Get a logger instance with the given name."""
    return logging.getLogger(f"mexiflow.{name}")


# ─── Structured Logging Helpers ───

class StructuredLogger:
    """Logger wrapper for structured logging with context."""
    
    def __init__(self, logger: logging.Logger):
        self._logger = logger
    
    def _log(self, level: int, message: str, **kwargs) -> None:
        """Log with extra fields."""
        extra = {k: v for k, v in kwargs.items() if v is not None}
        self._logger.log(level, message, extra=extra)
    
    def debug(self, message: str, **kwargs) -> None:
        self._log(logging.DEBUG, message, **kwargs)
    
    def info(self, message: str, **kwargs) -> None:
        self._log(logging.INFO, message, **kwargs)
    
    def warning(self, message: str, **kwargs) -> None:
        self._log(logging.WARNING, message, **kwargs)
    
    def error(self, message: str, **kwargs) -> None:
        self._log(logging.ERROR, message, **kwargs)
    
    def critical(self, message: str, **kwargs) -> None:
        self._log(logging.CRITICAL, message, **kwargs)
    
    def exception(self, message: str, **kwargs) -> None:
        self._logger.exception(message, extra={k: v for k, v in kwargs.items() if v is not None})


def get_structured_logger(name: str) -> StructuredLogger:
    """Get a structured logger instance."""
    return StructuredLogger(get_logger(name))


# ─── Audit Logging ───

audit_logger = get_structured_logger("audit")


def log_audit(
    action: str,
    resource_type: str,
    resource_id: Optional[str] = None,
    facility_id: Optional[str] = None,
    actor_id: Optional[str] = None,
    actor_role: Optional[str] = None,
    details: Optional[dict] = None,
    result: str = "SUCCESS",
    error_message: Optional[str] = None,
    correlation_id: Optional[str] = None,
) -> None:
    """Log an audit event (also persisted to database via AuditEvent model)."""
    audit_logger.info(
        f"AUDIT: {action}",
        action=action,
        resource_type=resource_type,
        resource_id=resource_id,
        facility_id=facility_id,
        actor_id=actor_id,
        actor_role=actor_role,
        details=details or {},
        result=result,
        error_message=error_message,
        correlation_id=correlation_id,
    )


# ─── Context Manager for Trace Correlation ───

from contextlib import contextmanager


@contextmanager
def trace_context(trace_id: Optional[str] = None, span_id: Optional[str] = None):
    """Context manager for trace correlation."""
    old_trace = trace_id_var.get()
    old_span = span_id_var.get()
    
    try:
        if trace_id:
            trace_id_var.set(trace_id)
        if span_id:
            span_id_var.set(span_id)
        yield
    finally:
        if old_trace is not None:
            trace_id_var.set(old_trace)
        else:
            trace_id_var.set(None)
        if old_span is not None:
            span_id_var.set(old_span)
        else:
            span_id_var.set(None)


@contextmanager
def user_context(user_id: Optional[str] = None, facility_id: Optional[str] = None):
    """Context manager for user/facility context."""
    old_user = user_id_var.get()
    old_facility = facility_id_var.get()
    
    try:
        if user_id:
            user_id_var.set(user_id)
        if facility_id:
            facility_id_var.set(facility_id)
        yield
    finally:
        if old_user is not None:
            user_id_var.set(old_user)
        else:
            user_id_var.set(None)
        if old_facility is not None:
            facility_id_var.set(old_facility)
        else:
            facility_id_var.set(None)


__all__ = [
    "setup_logging",
    "get_logger",
    "get_structured_logger",
    "log_audit",
    "trace_context",
    "user_context",
    "get_trace_id",
    "set_trace_id",
    "get_span_id",
    "set_span_id",
    "set_user_context",
    "JsonFormatter",
    "TextFormatter",
]