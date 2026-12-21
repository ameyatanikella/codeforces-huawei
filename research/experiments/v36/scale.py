# Long time diagnostic only. Reuse the paired runner and record approved time per row.
from pathlib import Path
s=Path('bench.py').read_text().replace('threading.Timer(12','threading.Timer(60').replace("wall<5","wall<1+max(4,float(dict(c.split('=')for c in cfg).get('ROUTE_TL',tl)))")
exec(s)
