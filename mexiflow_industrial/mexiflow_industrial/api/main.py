"""MexiFLOW Industrial — FastAPI Application

Main application entry point with middleware, exception handling, and route registration.
"""

from __future__ import annotations

from contextlib import asynccontextmanager
from typing import AsyncGenerator

from fastapi import FastAPI, Request, Response
from fastapi.middleware.cors import CORSMiddleware
from fastapi.middleware.gzip import GZipMiddleware
from fastapi.responses import JSONResponse
from fastapi.exceptions import RequestValidationError
from starlette.exceptions import HTTPException as StarletteHTTPException

from mexiflow_industrial.config import get_config, APIConfig, SecurityConfig
from mexiflow_industrial.core.database import init_database, close_database, check_database_health
from mexiflow_industrial.core.logging import setup_logging, get_logger, trace_context


# ─── Lifespan ───

@asynccontextmanager
async def lifespan(app: FastAPI) -> AsyncGenerator[None, None]:
    """Application lifespan manager."""
    config = get_config()
    
    # Setup logging
    setup_logging(config.logging)
    logger = get_logger("main")
    
    logger.info(
        "Starting MexiFLOW Industrial",
        version=config.app_version,
        environment=config.environment,
    )
    
    # Initialize database
    try:
        await init_database(drop_existing=config.debug and config.environment == "development")
        logger.info("Database initialized")
    except Exception as e:
        logger.error("Database initialization failed", error=str(e))
        raise
    
    # Log configuration (sanitized)
    logger.info(
        "Configuration loaded",
        api_host=config.api.host,
        api_port=config.api.port,
        database_url=str(config.database.url).split("@")[0] if "@" in config.database.url else config.database.url,
        ai_enabled=config.ai.enabled,
        fc_flow_enabled=config.fc_flow.enabled,
        peu_enabled=config.peu.enabled,
        dashboard_enabled=config.dashboard.enabled,
    )
    
    yield
    
    # Shutdown
    logger.info("Shutting down MexiFLOW Industrial")
    await close_database()
    logger.info("Database connections closed")


# ─── Application Factory ───

def create_app() -> FastAPI:
    """Create and configure the FastAPI application."""
    config = get_config()
    api_config: APIConfig = config.api
    security_config: SecurityConfig = config.security
    
    app = FastAPI(
        title="MexiFLOW Industrial API",
        version=config.app_version,
        description="Industrial Intelligence, Orchestration, Monitoring, and Automation",
        docs_url="/docs" if config.debug else None,
        redoc_url="/redoc" if config.debug else None,
        openapi_url="/openapi.json" if config.debug else None,
        lifespan=lifespan,
    )
    
    # ─── Middleware ───
    
    # CORS
    app.add_middleware(
        CORSMiddleware,
        allow_origins=api_config.cors_origins,
        allow_credentials=True,
        allow_methods=["*"],
        allow_headers=["*"],
    )
    
    # GZip compression
    app.add_middleware(GZipMiddleware, minimum_size=1000)
    
    # Trace correlation middleware
    @app.middleware("http")
    async def trace_middleware(request: Request, call_next):
        trace_id = request.headers.get("X-Trace-ID") or request.headers.get("X-Request-ID")
        with trace_context(trace_id=trace_id):
            response = await call_next(request)
            response.headers["X-Trace-ID"] = trace_id_var.get() or ""
            return response
    
    # Security headers middleware
    @app.middleware("http")
    async def security_headers_middleware(request: Request, call_next):
        response = await call_next(request)
        response.headers["X-Content-Type-Options"] = "nosniff"
        response.headers["X-Frame-Options"] = "DENY"
        response.headers["X-XSS-Protection"] = "1; mode=block"
        response.headers["Referrer-Policy"] = "strict-origin-when-cross-origin"
        if not config.debug:
            response.headers["Strict-Transport-Security"] = "max-age=31536000; includeSubDomains"
        return response
    
    # ─── Exception Handlers ───
    
    @app.exception_handler(StarletteHTTPException)
    async def http_exception_handler(request: Request, exc: StarletteHTTPException):
        logger = get_logger("exceptions")
        logger.warning(
            "HTTP exception",
            status_code=exc.status_code,
            detail=exc.detail,
            path=request.url.path,
        )
        return JSONResponse(
            status_code=exc.status_code,
            content={
                "error": {
                    "code": exc.status_code,
                    "message": exc.detail,
                    "type": "HTTPException",
                }
            },
        )
    
    @app.exception_handler(RequestValidationError)
    async def validation_exception_handler(request: Request, exc: RequestValidationError):
        logger = get_logger("exceptions")
        logger.warning(
            "Validation error",
            errors=exc.errors(),
            path=request.url.path,
        )
        return JSONResponse(
            status_code=422,
            content={
                "error": {
                    "code": 422,
                    "message": "Validation failed",
                    "type": "ValidationError",
                    "details": exc.errors(),
                }
            },
        )
    
    @app.exception_handler(Exception)
    async def general_exception_handler(request: Request, exc: Exception):
        logger = get_logger("exceptions")
        logger.error(
            "Unhandled exception",
            error=str(exc),
            type=type(exc).__name__,
            path=request.url.path,
            exc_info=True,
        )
        return JSONResponse(
            status_code=500,
            content={
                "error": {
                    "code": 500,
                    "message": "Internal server error" if not config.debug else str(exc),
                    "type": "InternalServerError",
                }
            },
        )
    
    # ─── Health Check ───
    
    @app.get("/health", tags=["Health"])
    async def health_check():
        """Basic health check endpoint."""
        return {
            "status": "healthy",
            "service": "MexiFLOW Industrial",
            "version": config.app_version,
            "environment": config.environment,
        }
    
    @app.get("/health/detailed", tags=["Health"])
    async def detailed_health_check():
        """Detailed health check with dependency status."""
        db_health = await check_database_health()
        
        overall_status = "healthy"
        if db_health["status"] != "healthy":
            overall_status = "degraded"
        
        return {
            "status": overall_status,
            "service": "MexiFLOW Industrial",
            "version": config.app_version,
            "environment": config.environment,
            "dependencies": {
                "database": db_health,
            },
            "features": {
                "ai": config.ai.enabled,
                "fc_flow": config.fc_flow.enabled,
                "peu": config.peu.enabled,
                "dashboard": config.dashboard.enabled,
            },
        }
    
    # ─── Root Endpoint ───
    
    @app.get("/", tags=["Root"])
    async def root():
        """API root endpoint."""
        return {
            "service": "MexiFLOW Industrial",
            "version": config.app_version,
            "description": "Industrial Intelligence, Orchestration, Monitoring, and Automation",
            "docs": "/docs" if config.debug else "Disabled in production",
            "health": "/health",
            "api": api_config.api_prefix,
        }
    
    # ─── Register API Routes ───
    
    # Import and register routers
    from mexiflow_industrial.api.routes import (
        organizations,
        facilities,
        assets,
        telemetry,
        events,
        incidents,
        ai,
        governance,
    )
    
    app.include_router(organizations.router, prefix=api_config.api_prefix)
    app.include_router(facilities.router, prefix=api_config.api_prefix)
    app.include_router(assets.router, prefix=api_config.api_prefix)
    app.include_router(telemetry.router, prefix=api_config.api_prefix)
    app.include_router(events.router, prefix=api_config.api_prefix)
    app.include_router(incidents.router, prefix=api_config.api_prefix)
    app.include_router(ai.router, prefix=api_config.api_prefix)
    app.include_router(governance.router, prefix=api_config.api_prefix)
    
    return app


# ─── Global App Instance ───

app = create_app()


# ─── CLI Entry Point ───

def run_server() -> None:
    """Run the API server using uvicorn."""
    import uvicorn
    
    config = get_config()
    api_config = config.api
    
    uvicorn.run(
        "mexiflow_industrial.api.main:app",
        host=api_config.host,
        port=api_config.port,
        reload=api_config.reload and config.debug,
        workers=api_config.workers if not config.debug else 1,
        log_config=None,  # Use our custom logging
    )


if __name__ == "__main__":
    run_server()