"""MexiFLOW Industrial — Main Entry Point

Unified application startup for API server and dashboard.
"""

from __future__ import annotations

import asyncio
import signal
import sys
from pathlib import Path
from typing import Optional

import uvicorn
from fastapi import FastAPI

from mexiflow_industrial.config import get_config
from mexiflow_industrial.core.database import init_database, close_database
from mexiflow_industrial.core.logging import setup_logging, get_logger
from mexiflow_industrial.api.main import create_app
from mexiflow_industrial.web.dashboard import run_dashboard_server


logger = get_logger("main")


class MexiFlowApplication:
    """Main MexiFLOW Industrial application."""
    
    def __init__(self):
        self.config = get_config()
        self.api_server: Optional[uvicorn.Server] = None
        self.dashboard_task: Optional[asyncio.Task] = None
        self.shutdown_event = asyncio.Event()
    
    async def initialize(self) -> None:
        """Initialize all application components."""
        # Setup logging
        setup_logging(self.config.logging)
        
        logger.info(
            "Initializing MexiFLOW Industrial",
            version=self.config.app_version,
            environment=self.config.environment,
        )
        
        # Initialize database
        await init_database(
            drop_existing=self.config.debug and self.config.environment == "development"
        )
        
        logger.info("Database initialized")
        
        # Initialize AI specialist roles
        await self._init_specialist_roles()
        
        logger.info("MexiFLOW Industrial initialized successfully")
    
    async def _init_specialist_roles(self) -> None:
        """Initialize default AI specialist roles."""
        from mexiflow_industrial.ai.specialists import SpecialistRegistry
        
        async with get_session() as db:
            registry = SpecialistRegistry(db)
            created = await registry.initialize_default_roles()
            if created:
                logger.info("Initialized AI specialist roles", count=len(created))
    
    async def start_api_server(self) -> None:
        """Start the FastAPI server."""
        api_config = self.config.api
        
        config = uvicorn.Config(
            app=create_app(),
            host=api_config.host,
            port=api_config.port,
            reload=api_config.reload and self.config.debug,
            workers=api_config.workers if not self.config.debug else 1,
            log_config=None,  # Use our custom logging
        )
        
        self.api_server = uvicorn.Server(config)
        
        logger.info(
            "Starting API server",
            host=api_config.host,
            port=api_config.port,
        )
        
        await self.api_server.serve()
    
    async def start_dashboard(self) -> None:
        """Start the dashboard server in a separate process."""
        if not self.config.dashboard.enabled:
            logger.info("Dashboard disabled, skipping")
            return
        
        dashboard_config = self.config.dashboard
        
        # Run dashboard in separate process using subprocess
        import subprocess
        import os
        
        repo_root = Path.cwd()
        
        # Start dashboard as subprocess
        proc = await asyncio.create_subprocess_exec(
            sys.executable,
            "-m", "mexiflow_industrial.web.dashboard",
            "--host", dashboard_config.host,
            "--port", str(dashboard_config.port),
            "--repo-root", str(repo_root),
            cwd=str(repo_root),
        )
        
        logger.info(
            "Dashboard server started",
            host=dashboard_config.host,
            port=dashboard_config.port,
            pid=proc.pid,
        )
        
        # Wait for process to complete (it won't unless killed)
        await proc.wait()
    
    async def run(self) -> None:
        """Run the complete application."""
        await self.initialize()
        
        # Setup signal handlers
        loop = asyncio.get_running_loop()
        for sig in (signal.SIGTERM, signal.SIGINT):
            loop.add_signal_handler(sig, self._shutdown)
        
        # Start both servers
        tasks = []
        
        if self.config.api.enabled:
            tasks.append(asyncio.create_task(self.start_api_server()))
        
        if self.config.dashboard.enabled:
            tasks.append(asyncio.create_task(self.start_dashboard()))
        
        if not tasks:
            logger.warning("No servers enabled!")
            return
        
        # Wait for shutdown signal
        await self.shutdown_event.wait()
        
        logger.info("Shutdown signal received, stopping servers...")
        
        # Stop API server
        if self.api_server:
            self.api_server.should_exit = True
        
        # Wait for tasks to complete
        for task in tasks:
            task.cancel()
            try:
                await task
            except asyncio.CancelledError:
                pass
        
        await self.shutdown()
    
    def _shutdown(self) -> None:
        """Handle shutdown signal."""
        logger.info("Shutdown signal received")
        self.shutdown_event.set()
    
    async def shutdown(self) -> None:
        """Graceful shutdown."""
        logger.info("Shutting down MexiFLOW Industrial")
        await close_database()
        logger.info("Shutdown complete")


async def main() -> int:
    """Main entry point."""
    app = MexiFlowApplication()
    
    try:
        await app.run()
        return 0
    except Exception as e:
        logger.error("Application error", error=str(e), exc_info=True)
        return 1


def run() -> None:
    """Synchronous entry point for console script."""
    exit_code = asyncio.run(main())
    sys.exit(exit_code)


if __name__ == "__main__":
    run()