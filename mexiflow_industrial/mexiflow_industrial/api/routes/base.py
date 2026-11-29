"""MexiFLOW Industrial — Base Route Utilities

Common dependencies, pagination, filtering, and response models.
"""

from __future__ import annotations

from typing import Generic, TypeVar, Optional, List, Any
from datetime import datetime, timezone
from pydantic import BaseModel, Field, ConfigDict
from fastapi import Query, Depends, HTTPException, status
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func, inspect
from sqlalchemy.orm import InstrumentedAttribute

from mexiflow_industrial.core.database import get_session
from mexiflow_industrial.core.logging import get_structured_logger, trace_context


# ─── Type Variables ───

ModelType = TypeVar("ModelType")
CreateSchemaType = TypeVar("CreateSchemaType")
UpdateSchemaType = TypeVar("UpdateSchemaType")


# ─── Pagination ───

class PaginationParams(BaseModel):
    """Pagination parameters."""
    page: int = Field(1, ge=1, description="Page number (1-indexed)")
    page_size: int = Field(20, ge=1, le=100, description="Items per page")
    
    @property
    def offset(self) -> int:
        return (self.page - 1) * self.page_size
    
    @property
    def limit(self) -> int:
        return self.page_size


def get_pagination(
    page: int = Query(1, ge=1, description="Page number"),
    page_size: int = Query(20, ge=1, le=100, description="Items per page"),
) -> PaginationParams:
    """FastAPI dependency for pagination."""
    return PaginationParams(page=page, page_size=page_size)


class PaginatedResponse(BaseModel, Generic[ModelType]):
    """Paginated response wrapper."""
    model_config = ConfigDict(arbitrary_types_allowed=True)
    
    items: List[ModelType]
    total: int
    page: int
    page_size: int
    total_pages: int
    
    @classmethod
    def create(
        cls,
        items: List[ModelType],
        total: int,
        pagination: PaginationParams,
    ) -> "PaginatedResponse[ModelType]":
        total_pages = (total + pagination.page_size - 1) // pagination.page_size
        return cls(
            items=items,
            total=total,
            page=pagination.page,
            page_size=pagination.page_size,
            total_pages=total_pages,
        )


# ─── Filtering ───

class FilterParams(BaseModel):
    """Generic filter parameters."""
    search: Optional[str] = Field(None, description="Search query")
    sort_by: Optional[str] = Field(None, description="Field to sort by")
    sort_order: str = Field("asc", pattern="^(asc|desc)$", description="Sort order")
    is_active: Optional[bool] = Field(None, description="Filter by active status")


def get_filters(
    search: Optional[str] = Query(None, description="Search query"),
    sort_by: Optional[str] = Query(None, description="Sort field"),
    sort_order: str = Query("asc", pattern="^(asc|desc)$"),
    is_active: Optional[bool] = Query(None, description="Filter by active status"),
) -> FilterParams:
    """FastAPI dependency for filtering."""
    return FilterParams(
        search=search,
        sort_by=sort_by,
        sort_order=sort_order,
        is_active=is_active,
    )


# ─── Database Session Dependency ───

async def get_db() -> AsyncGenerator[AsyncSession, None]:
    """FastAPI dependency for database session."""
    async with get_session() as session:
        yield session


# ─── Base CRUD Service ───

logger = get_structured_logger("crud")


class CRUDBase(Generic[ModelType, CreateSchemaType, UpdateSchemaType]):
    """Base CRUD operations for a model."""
    
    def __init__(self, model: type[ModelType]):
        self.model = model
        self.logger = get_structured_logger(f"crud.{model.__name__.lower()}")
    
    async def get(self, db: AsyncSession, id: str) -> Optional[ModelType]:
        """Get a single record by ID."""
        result = await db.execute(select(self.model).where(self.model.id == id))
        return result.scalar_one_or_none()
    
    async def get_multi(
        self,
        db: AsyncSession,
        *,
        pagination: PaginationParams,
        filters: FilterParams,
        extra_filters: list = None,
    ) -> tuple[List[ModelType], int]:
        """Get multiple records with pagination and filtering."""
        query = select(self.model)
        count_query = select(func.count(self.model.id))
        
        # Apply filters
        if filters.is_active is not None and hasattr(self.model, "is_active"):
            query = query.where(self.model.is_active == filters.is_active)
            count_query = count_query.where(self.model.is_active == filters.is_active)
        
        if filters.search and hasattr(self.model, "name"):
            search_term = f"%{filters.search}%"
            query = query.where(self.model.name.ilike(search_term))
            count_query = count_query.where(self.model.name.ilike(search_term))
        
        if filters.search and hasattr(self.model, "code"):
            search_term = f"%{filters.search}%"
            query = query.where(self.model.code.ilike(search_term))
            count_query = count_query.where(self.model.code.ilike(search_term))
        
        # Apply extra filters
        if extra_filters:
            for f in extra_filters:
                query = query.where(f)
                count_query = count_query.where(f)
        
        # Apply sorting
        if filters.sort_by and hasattr(self.model, filters.sort_by):
            sort_col: InstrumentedAttribute = getattr(self.model, filters.sort_by)
            if filters.sort_order == "desc":
                query = query.order_by(sort_col.desc())
            else:
                query = query.order_by(sort_col.asc())
        elif hasattr(self.model, "created_at"):
            query = query.order_by(self.model.created_at.desc())
        
        # Apply pagination
        query = query.offset(pagination.offset).limit(pagination.limit)
        
        # Execute
        result = await db.execute(query)
        items = list(result.scalars().all())
        
        count_result = await db.execute(count_query)
        total = count_result.scalar_one()
        
        return items, total
    
    async def create(self, db: AsyncSession, obj_in: CreateSchemaType) -> ModelType:
        """Create a new record."""
        obj_data = obj_in.model_dump() if hasattr(obj_in, "model_dump") else obj_in
        db_obj = self.model(**obj_data)
        db.add(db_obj)
        await db.flush()
        await db.refresh(db_obj)
        
        self.logger.info("Created", id=db_obj.id, model=self.model.__name__)
        return db_obj
    
    async def update(
        self,
        db: AsyncSession,
        db_obj: ModelType,
        obj_in: UpdateSchemaType,
    ) -> ModelType:
        """Update an existing record."""
        obj_data = obj_in.model_dump(exclude_unset=True) if hasattr(obj_in, "model_dump") else obj_in
        
        for field, value in obj_data.items():
            if hasattr(db_obj, field):
                setattr(db_obj, field, value)
        
        if hasattr(db_obj, "updated_at"):
            db_obj.updated_at = datetime.now(timezone.utc)
        
        await db.flush()
        await db.refresh(db_obj)
        
        self.logger.info("Updated", id=db_obj.id, model=self.model.__name__)
        return db_obj
    
    async def delete(self, db: AsyncSession, id: str) -> bool:
        """Soft delete a record (set is_active=False)."""
        obj = await self.get(db, id)
        if not obj:
            return False
        
        if hasattr(obj, "is_active"):
            obj.is_active = False
            if hasattr(obj, "updated_at"):
                obj.updated_at = datetime.now(timezone.utc)
            await db.flush()
            self.logger.info("Soft deleted", id=id, model=self.model.__name__)
            return True
        
        # Hard delete if no soft delete
        await db.delete(obj)
        await db.flush()
        self.logger.info("Hard deleted", id=id, model=self.model.__name__)
        return True
    
    async def hard_delete(self, db: AsyncSession, id: str) -> bool:
        """Permanently delete a record."""
        obj = await self.get(db, id)
        if not obj:
            return False
        await db.delete(obj)
        await db.flush()
        self.logger.warning("Hard deleted", id=id, model=self.model.__name__)
        return True


# ─── Common Response Models ───

class MessageResponse(BaseModel):
    """Simple message response."""
    message: str
    success: bool = True


class ErrorResponse(BaseModel):
    """Error response."""
    error: dict


# ─── Trace Context Dependency ───

def get_trace_context() -> dict:
    """Get current trace context for logging."""
    from mexiflow_industrial.core.logging import (
        get_trace_id, get_span_id, user_id_var, facility_id_var
    )
    return {
        "trace_id": get_trace_id(),
        "span_id": get_span_id(),
        "user_id": user_id_var.get(),
        "facility_id": facility_id_var.get(),
    }


# ─── Validation Helpers ───

def validate_ulid(value: str, field_name: str = "id") -> str:
    """Validate ULID format."""
    if not value or len(value) != 26:
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail=f"Invalid {field_name}: must be 26-character ULID"
        )
    # Basic ULID character set check (Crockford's base32)
    valid_chars = set("0123456789ABCDEFGHJKMNPQRSTVWXYZ")
    if not all(c in valid_chars for c in value.upper()):
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail=f"Invalid {field_name}: contains invalid characters"
        )
    return value


# ─── Export ───

__all__ = [
    "PaginationParams",
    "get_pagination",
    "PaginatedResponse",
    "FilterParams",
    "get_filters",
    "get_db",
    "CRUDBase",
    "MessageResponse",
    "ErrorResponse",
    "get_trace_context",
    "validate_ulid",
]