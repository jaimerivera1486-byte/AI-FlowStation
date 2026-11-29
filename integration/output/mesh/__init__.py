"""
AiZQuad Lab — FC_FLOW MESH
Master sovereign entry point.
All rooms. All surfaces. One mesh.
"""

from . import mexiflow_demo  # noqa: F401

MESH_VERSION = "1.0"

def get_room(name: str):
    """Get a room package by name."""
    import importlib
    safe = name.replace('-', '_')
    return importlib.import_module(f'.{safe}', package=__name__)
