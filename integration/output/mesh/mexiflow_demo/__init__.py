"""
AiZQuad Lab — MEXIFLOW-DEMO Room Package
Sovereign mesh entry point.
AI sees the surface. Logic stays locked.
"""

from . import _surface  # noqa: F401

from . import config  # noqa: F401
from . import core  # noqa: F401
from . import data  # noqa: F401

ROOM = "mexiflow-demo"

def get_surface():
    """Return the approved public surface for mexiflow-demo."""
    return _surface
