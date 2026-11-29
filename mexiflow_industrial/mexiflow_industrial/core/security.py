"""MexiFLOW Industrial — Security Utilities

Password hashing, JWT token management, and cryptographic utilities.
"""

from __future__ import annotations

from datetime import datetime, timezone, timedelta
from typing import Optional
from dataclasses import dataclass
import hashlib
import secrets
import jwt
from passlib.context import CryptContext
from jwt.exceptions import PyJWTError

from mexiflow_industrial.config import get_config


# ─── Password Hashing ───

pwd_context = CryptContext(schemes=["argon2", "bcrypt"], deprecated="auto")


def hash_password(password: str) -> str:
    """Hash a password using Argon2."""
    return pwd_context.hash(password)


def verify_password(plain_password: str, hashed_password: str) -> bool:
    """Verify a password against its hash."""
    return pwd_context.verify(plain_password, hashed_password)


# ─── Token Data ───

@dataclass
class TokenData:
    """JWT token payload."""
    sub: str  # operator ID
    username: str
    roles: list[str]
    session_id: str
    exp: Optional[datetime] = None
    iat: Optional[datetime] = None
    type: str = "access"  # access or refresh


# ─── Token Creation ───

def create_access_token(data: TokenData) -> str:
    """Create JWT access token."""
    config = get_config()
    security_config = config.security
    
    now = datetime.now(timezone.utc)
    expire = now + timedelta(minutes=security_config.access_token_expire_minutes)
    
    payload = {
        "sub": data.sub,
        "username": data.username,
        "roles": data.roles,
        "session_id": data.session_id,
        "type": "access",
        "iat": now,
        "exp": expire,
    }
    
    return jwt.encode(
        payload,
        security_config.secret_key,
        algorithm=security_config.algorithm,
    )


def create_refresh_token(data: TokenData) -> str:
    """Create JWT refresh token."""
    config = get_config()
    security_config = config.security
    
    now = datetime.now(timezone.utc)
    expire = now + timedelta(days=security_config.refresh_token_expire_days)
    
    payload = {
        "sub": data.sub,
        "username": data.username,
        "roles": data.roles,
        "session_id": data.session_id,
        "type": "refresh",
        "iat": now,
        "exp": expire,
    }
    
    return jwt.encode(
        payload,
        security_config.secret_key,
        algorithm=security_config.algorithm,
    )


def decode_token(token: str) -> TokenData:
    """Decode and validate JWT token."""
    config = get_config()
    security_config = config.security
    
    try:
        payload = jwt.decode(
            token,
            security_config.secret_key,
            algorithms=[security_config.algorithm],
        )
    except PyJWTError as e:
        raise PyJWTError(f"Token validation failed: {e}")
    
    return TokenData(
        sub=payload["sub"],
        username=payload["username"],
        roles=payload["roles"],
        session_id=payload["session_id"],
        exp=datetime.fromtimestamp(payload["exp"], tz=timezone.utc) if "exp" in payload else None,
        iat=datetime.fromtimestamp(payload["iat"], tz=timezone.utc) if "iat" in payload else None,
        type=payload.get("type", "access"),
    )


def generate_session_token() -> str:
    """Generate a secure random session token."""
    return secrets.token_urlsafe(32)


def hash_token(token: str) -> str:
    """Hash a token for storage."""
    return hashlib.sha256(token.encode()).hexdigest()


# ─── Cryptographic Utilities ───

def generate_ulid() -> str:
    """Generate a new ULID."""
    import ulid
    return str(ulid.new())


def constant_time_compare(a: str, b: str) -> bool:
    """Constant-time string comparison."""
    return secrets.compare_digest(a, b)


# ─── Export ───

__all__ = [
    "hash_password",
    "verify_password",
    "TokenData",
    "create_access_token",
    "create_refresh_token",
    "decode_token",
    "generate_session_token",
    "hash_token",
    "generate_ulid",
    "constant_time_compare",
]