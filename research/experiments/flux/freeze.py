from pathlib import Path
import re,sys
d=Path(__file__).parent
source,name,*params=sys.argv[1:]
vals={'LINK':'.62','PACE':'.7','HOT':'.12','WIDTH':'1','PERIOD':'0','BASE':'.84','KEEP':'.2'}
vals.update(dict(p.split('=')for p in params))
s=(d/(source+'.cpp')).read_text()
s=re.sub(r'#include "([^"]+)"',lambda m:(d/m[1]).read_text().rstrip(),s)
s=re.sub(r'(?:integer|realvar)\("([A-Z0-9]+)",([0-9.]+)\)',lambda m:vals.get(m[1],m[2]),s)
s=s.replace('double rate=.14;', 'double rate=.14;')
s=s.replace(' if(n>1&&mode==0)', ' if(n>1&&mode==0)')
s='// v40 research prototype '+name+' | C++23\n'+s
z=Path('research/sources/former_names/solver_'+name+'.cpp')
assert not z.exists()or s==z.read_text()
z.write_text(s)
print(z,len(s.encode())+s.count('\n'))
