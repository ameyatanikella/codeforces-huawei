from pathlib import Path
import os,sys,subprocess,csv,re
d=Path(os.environ['D'])
paths=[Path('../../sources/former_names/solver_v20.cpp'),Path('../../sources/former_names/solver_v27b.cpp'),Path('../../sources/former_names/solver_v36.cpp'),d/'countgraph.cpp']
for p in paths:
 src=d/('cold'+p.stem.replace('solver_','')+'.cpp')
 src.write_text('''#define main entryPoint
#include "'''+str(p.resolve())+'''"
#undef main
int main(){
 auto start=std::chrono::steady_clock::now();
 int v=entryPoint();
 double dt=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
 std::fprintf(stderr,"INTERNAL '' + str(p.stem) + '' %.8lf\\n",dt);
 return v;
}
'''.replace("'' + str(p.stem) + ''",p.stem))
 subprocess.run(['g++','-O3','-march=native','-std=c++20','-Wall',str(src),'-o',str(src.with_suffix(''))],check=True)
s=Path('bench.py').read_text().replace("arms=['v20','v27b']+other","arms=['coldv20','coldv27b','coldv36','coldcountgraph']")
s=s.replace(' for x in paths:', ' for x in paths[:4]:')
s=s.replace('for fam in panels.split(\',\'):',"for fam in ['shh']:")
sys.argv=['clocktest','graphclock','full','shh']
exec(s)
for k in csv.DictReader(open('graphclock.csv')):
 t=float(k['time'])
 j=base/'graphclock'/(k['file']+'_'+k['arm']+'.err')
 internal=float(next(x for x in j.read_text().splitlines()if x.startswith('INTERNAL')).split()[-1])
 print(k['arm'],k['file'],k['valid'],*['%.5f'%v for v in [t,internal,t-internal,float(k['cpu'])]])
