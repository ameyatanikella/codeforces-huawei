from pathlib import Path
import subprocess as sp
s=Path('versions/compact/undertow.cpp').read_text()
q='Lh=recovery/Uv;'
assert s.count(q)==1
s=s.replace(q,q+'if(Xp>=Tb){layers=Xp>.57?16:8;Lh*=Xp>.57?1.6:1.12;}')
p=Path('versions/compact/shelf914.cpp')
p.write_text(s)
raw=Path('research/sources/former_names/solver_undertow.cpp').read_text().replace('  extension=recovery/invT;', '''  extension=recovery/invT;
  if(fraction>=origin){
   layers=fraction>.57?16:8;
   extension*=fraction>.57?1.6:1.12;
  }''')
Path('research/sources/former_names/solver_shelf914.cpp').write_text(raw)
def fingerprint(s):
 x=0
 for c in ''.join(s.split()):x=(31*x+ord(c))%2**32
 return x
print(len(s)+s.count('\n'),fingerprint(s),flush=True)
sp.run(['g++-16','-O3','-march=native','-std=c++23',p,'-o','bin/crest914/shelf914'],check=True)
