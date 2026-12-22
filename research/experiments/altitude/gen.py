from pathlib import Path
import sys
d=Path(__file__).parent
tag=sys.argv[1]
s=Path('research/sources/former_names/solver_v39b.cpp').read_text()
def sub(a,b):
 global s
 assert s.count(a)==1, (a,s.count(a))
 s=s.replace(a,b)
exec((d/(tag+'.py')).read_text())
Path('bin/altitude/'+tag+'.cpp').write_text(s)
