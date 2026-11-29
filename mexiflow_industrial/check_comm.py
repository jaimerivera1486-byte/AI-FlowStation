import asyncio
import os
import sys
sys.path.insert(0, '.')

os.environ['MEXIFLOW_ENV'] = 'development'

from mexiflow_industrial.config import get_config, reset_config_cache
from mexiflow_industrial.core.database import init_database, get_session
from mexiflow_industrial.domain.models import Asset
from sqlalchemy import select

async def check():
    config = get_config()
    config.database.url = 'sqlite+aiosqlite:///./data/mexiflow.db'
    await init_database(drop_existing=False)
    
    async with get_session() as db:
        from sqlalchemy import select
        from mexiflow_industrial.domain.models import Asset
        result = await db.execute(select(Asset).where(Asset.asset_type == 'comm_endpoint'))
        assets = list(result.scalars().all())
        for a in assets:
            print(f'  {a.code}: {a.name} (id={a.id})')

asyncio.run(check())
