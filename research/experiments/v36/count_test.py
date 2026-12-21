import os
from pathlib import Path
v='FIT="7",COMBINE=".43",PUSH=".52"' if os.environ["KIND"]=="count" else 'FIT="1",RENEW="1",PUSH=".56",COMBINE=".53"'
exec(Path('checkgraphrun.py').read_text().replace('checkgraph','checkcount').replace("FIT='2',PUSH='0',USED='0',COMBINE='.5'",v))
