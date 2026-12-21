from pathlib import Path
from pack import pack
s=Path('../../sources/solver_v35b.cpp').read_text()
assert s.count('envs("ROUTE_TL","4.75")')==1
s=s.replace('envs("ROUTE_TL","4.75")','envs("ROUTE_TL","4.60")')
Path('../../sources/solver_v35b.cpp').write_text(s)
Path('../../../versions/v35b.cpp').write_text(pack(s))
