"""MexiFLOW Industrial — Database Core

SQLAlchemy 2.0 async setup with SQLite (dev) and PostgreSQL (prod) support.
"""

from __future__ import annotations

from contextlib import asynccontextmanager
from typing import AsyncGenerator, Optional
from pathlib import Path

from sqlalchemy import MetaData, event, inspect
from sqlalchemy.ext.asyncio import (
    AsyncEngine,
    AsyncSession,
    async_sessionmaker,
    create_async_engine,
)
from sqlalchemy.orm import DeclarativeBase
from sqlalchemy.pool import NullPool

from mexiflow_industrial.config import get_config


# ─── Naming Convention for Constraints ───
# Ensures consistent, predictable constraint names across dialects
NAMING_CONVENTION = {
    "ix": "ix_%(column_0_label)s",
    "uq": "uq_%(table_name)s_%(column_0_name)s",
    "ck": "ck_%(table_name)s_%(constraint_name)s",
    "fk": "fk_%(table_name)s_%(column_0_name)s_%(referred_table_name)s",
    "pk": "pk_%(table_name)s",
}

metadata = MetaData(naming_convention=NAMING_CONVENTION)


class Base(DeclarativeBase):
    """Base class for all ORM models."""
    metadata = metadata
    
    def __repr__(self) -> str:
        cols = [f"{c.name}={getattr(self, c.name)!r}" for c in self.__table__.columns if c.primary_key]
        return f"<{self.__class__.__name__}({', '.join(cols)})>"


# ─── Engine & Session Management ───

_engine: Optional[AsyncEngine] = None
_session_factory: Optional[async_sessionmaker[AsyncSession]] = None


def get_engine() -> AsyncEngine:
    """Get or create the async database engine."""
    global _engine
    if _engine is not None:
        return _engine
    
    config = get_config()
    url = config.database.url
    
    # Engine options
    engine_kwargs = {
        "echo": config.database.echo,
        "pool_pre_ping": True,
    }
    
    # SQLite-specific: use NullPool for async, enable WAL mode
    if url.startswith("sqlite"):
        engine_kwargs["poolclass"] = NullPool
        engine_kwargs["connect_args"] = {"check_same_thread": False}
    else:
        # PostgreSQL and others
        engine_kwargs["pool_size"] = config.database.pool_size
        engine_kwargs["max_overflow"] = config.database.max_overflow
        engine_kwargs["pool_timeout"] = config.database.pool_timeout
    
    _engine = create_async_engine(url, **engine_kwargs)
    
    # SQLite: Enable WAL mode and foreign keys
    if url.startswith("sqlite"):
        @event.listens_for(_engine.sync_engine, "connect")
        def set_sqlite_pragma(dbapi_connection, connection_record):
            cursor = dbapi_connection.cursor()
            cursor.execute("PRAGMA journal_mode=WAL")
            cursor.execute("PRAGMA foreign_keys=ON")
            cursor.execute("PRAGMA synchronous=NORMAL")
            cursor.execute("PRAGMA busy_timeout=5000")
            cursor.close()
    
    return _engine


def get_session_factory() -> async_sessionmaker[AsyncSession]:
    """Get or create the async session factory."""
    global _session_factory
    if _session_factory is not None:
        return _session_factory
    
    engine = get_engine()
    _session_factory = async_sessionmaker(
        engine,
        class_=AsyncSession,
        expire_on_commit=False,
        autoflush=False,
    )
    return _session_factory


@asynccontextmanager
async def get_session() -> AsyncGenerator[AsyncSession, None]:
    """Async context manager for database sessions."""
    factory = get_session_factory()
    async with factory() as session:
        try:
            yield session
            await session.commit()
        except Exception:
            await session.rollback()
            raise
        finally:
            await session.close()


async def init_database(drop_existing: bool = False) -> None:
    """Initialize database schema.
    
    Args:
        drop_existing: If True, drop all tables first (DEVELOPMENT ONLY)
    """
    engine = get_engine()
    
    # Import all models to register them
    from mexiflow_industrial.domain import models  # noqa: F401
    
    async with engine.begin() as conn:
        if drop_existing:
            await conn.run_sync(Base.metadata.drop_all)
        await conn.run_sync(Base.metadata.create_all)
    
    # Verify tables created
    async with engine.connect() as conn:
        result = await conn.run_sync(lambda sync_conn: inspect(sync_conn).get_table_names())
        print(f"Database initialized. Tables: {', '.join(sorted(result))}")


async def close_database() -> None:
    """Close database connections."""
    global _engine, _session_factory
    if _engine is not None:
        await _engine.dispose()
        _engine = None
        _session_factory = None


# ─── Health Check ───

async def check_database_health() -> dict:
    """Check database connectivity and basic status."""
    try:
        engine = get_engine()
        async with engine.connect() as conn:
            await conn.execute("SELECT 1")
        
        # Get table counts (lightweight)
        async with get_session() as session:
            from sqlalchemy import text
            tables = await session.run_sync(
                lambda sync_session: inspect(sync_session.bind).get_table_names()
            )
        
        return {
            "status": "healthy",
            "engine": str(engine.url).split("@")[0],  # Hide credentials
            "tables": len(tables),
            "table_names": sorted(tables),
        }
    except Exception as e:
        return {
            "status": "unhealthy",
            "error": str(e),
        }


# ─── Migration Helpers (for future Alembic integration) ───

def get_migration_context():
    """Get Alembic migration context (when Alembic is added)."""
    # Placeholder for future Alembic integration
    pass


# ─── Testing Support ───

async def create_test_database() -> AsyncEngine:
    """Create a temporary test database (SQLite in-memory)."""
    test_engine = create_async_engine(
        "sqlite+aiosqlite:///:memory:",
        poolclass=NullPool,
        connect_args={"check_same_thread": False},
    )
    
    @event.listens_for(test_engine.sync_engine, "connect")
    def set_sqlite_pragma(dbapi_connection, connection_record):
        cursor = dbapi_connection.cursor()
        cursor.execute("PRAGMA journal_mode=WAL")
        cursor.execute("PRAGMA foreign_keys=ON")
        cursor.close()
    
    async with test_engine.begin() as conn:
        from mexiflow_industrial.domain import models  # noqa: F401
        await conn.run_sync(Base.metadata.create_all)
    
    return test_engine


async def drop_test_database(engine: AsyncEngine) -> None:
    """Drop test database."""
    await engine.dispose()


__all__ = [
    "Base",
    "metadata",
    "get_engine",
    "get_session_factory",
    "get_session",
    "init_database",
    "close_database",
    "check_database_health",
    "create_test_database",
    "drop_test_database",
]