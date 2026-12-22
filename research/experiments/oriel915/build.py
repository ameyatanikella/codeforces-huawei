from pathlib import Path
import subprocess as sp,sys,os
B=Path('bin/oriel915')
D=Path(__file__).parent
S=Path('research/sources/former_names')
def read(name):return (S/('solver_'+name+'.cpp')).read_text()
def inc(name):return (D/(name+'.inc')).read_text()
def one(z,k,v):
 assert z.count(k)==1,(k,z.count(k))
 return z.replace(k,v)
def rep(z,k,l,v=''):
 a=z.index(k);b=z.index(l,a)
 return z[:a]+v+z[b:]
def build(name,z,opts=()):
 p=B/(name+'.cpp');p.write_text(z)
 with open(B/(name+'.build'),'w') as w:
  q=sp.run(['g++-16','-std=c++23','-O3','-march=native','-Wall','-Wextra','-Wno-unused-parameter',*opts,p,'-o',B/name],stdout=w,stderr=w)
 if q.returncode: print((B/(name+'.build')).read_text()[:2100]);raise ValueError(name)
 print(name,len(z),'built',flush=True)
def walk():
 z=one(read('kagu'),'static void anneal(',inc('open')+'\nstatic void anneal(')
 z=one(z,'const double curve=', '''int option=atoi(envs("MODE","0"));
 int walkrate=atoi(envs("PER","16"));path0.variants=option;
 path0.rnd=atof(envs("RND",".75"));path0.degree=atoi(envs("DEG","6"));
 path0.depth=atoi(envs("DEP","10"));path0.width=atoi(envs("WID","3"));path0.minPay=atof(envs("PAY",".14"));
 path0.weight0=atof(envs("DUAL","1"));
 const double curve=''')
 z=one(z,'  extension=recovery/invT;','''  if(soft&&walkrate&&fraction>.12&&!(iters&(walkrate-1))){
   if(path0.walk(s,win,rng,invT,price,pressure)){++accepted;tide.record(s);}
   continue;
  }
  extension=recovery/invT;''')
 z=one(z,'purse.reset();closeWindows();','''fprintf(stderr,"steps %ld attempts %d length %d closed %d done %d pos %d best %.8f\\n",iters,path0.runs,path0.steps,path0.closed,path0.gainSteps,path0.full,BEST_F);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  build(name,globals()[name]())
