from pathlib import Path
import hashlib,sys
d=Path(__file__).parent
base=Path('research/sources/former_names/solver_eddy.cpp').read_text()
assert hashlib.sha256(Path('research/sources/former_names/solver_eddy.cpp').read_bytes()).hexdigest()=='59fc68041acfee810d3b45fc64dec4c91414338f3f160f03a4b30dfc3c0543d2'
def replace(s,old,new):
 assert s.count(old)==1,old
 return s.replace(old,new)
def save(label,s):
 p=Path('bin/stride',label+'.cpp')
 if p.exists():assert p.read_text()==s
 else:p.write_text(s)
