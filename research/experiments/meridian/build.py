from pathlib import Path
import os,sys,shutil,concurrent.futures,subprocess as sp
D=Path('research/experiments/meridian')
B=Path('bin/meridian')
def replace(s,a,b,n=1):
 assert s.count(a)==n,(s.count(a),a[:100])
 return s.replace(a,b)
def section(s,a,b,z):
 i=s.index(a);j=s.index(b,i)
 return s[:i]+z+s[j:]
def kagu():
 s=(B/'base.cpp').read_text()
 assert s==Path('research/sources/former_names/solver_kagu.cpp').read_text()
 return s
def compile_one(name,s,opt=(),output=None):
 p=B/(name+'.cpp')
 if not p.exists()or p.read_text()!=s:p.write_text(s)
 dest=B/(output or name)
 with (B/(name+'.build')).open('w')as log:
  x=sp.run(['g++-16','-O3','-std=c++23','-march=native','-Wall',*opt,str(p),'-o',str(dest)],stdout=log,stderr=log)
 if x.returncode:
  print((B/(name+'.build')).read_text()[:1500]);raise RuntimeError(name)
 print('compiled',name,len(s),flush=True)
def many(programs):
 with concurrent.futures.ThreadPoolExecutor(min(6,len(programs)))as p:list(p.map(lambda a:compile_one(*a),programs.items()))
def meter(s):
 s=replace(s,'static bool retried;', '''struct Stats{
 long long tries,expanded,moves,ok,visited,leg,accept,reverts,total,removed,fan,quick;
} met;
static bool retried;''')
 for a,b in [('if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retried=false,++met.tries; ++met.expanded;'),
    ('turn(s,w,m,v);room-', '++met.moves;turn(s,w,m,v);room-'),
    ('int k=t<0?options[~t].k:side?k1:k0;', 'int k=t<0?options[~t].k:side?k1:k0;++met.visited;'),
    ('if(rem+pressure*d<=bound)continue;', 'if(rem+pressure*d<=bound)continue;++met.leg;'),
    ('turn(s,w,h,p);return true;', '++met.accept;turn(s,w,h,p);return true;'),
    ('turn(s,w,inv,-v);cell=', '++met.reverts;turn(s,w,inv,-v);cell='),
    ('if(!fan(s,rng,m,invT', '++met.fan;if(!fan(s,rng,m,invT'),
    ('else if(!quick(s,rng,m))continue;', 'else {++met.quick;if(!quick(s,rng,m))continue;}'),
    ('double d=deltaF(s,m,1,price);\n  if(soft)', '++met.total;double d=deltaF(s,m,1,price);\n  if(soft)'),
    ('if(filter0.select(s,m,d,coin', '++met.removed;if(filter0.select(s,m,d,coin'),
    ('tide.record(s);++accepted;if(!win.total)offerBest(s);','tide.record(s);++accepted;++met.ok;if(!win.total)offerBest(s);')]:
  s=replace(s,a,b)
 s=replace(s,'double frac=(t-start)*invDur;fraction=frac;',r'''double frac=(t-start)*invDur;fraction=frac;
   static int epoch=0;
   if(frac>=epoch*.05){
    auto score=[](double f){return exp(f)*100/max(1.,U);};
    if(fullCost(s.p)!=s.cost)abort();ll gg,ee;fullGEi(s.p,gg,ee);if(gg!=s.Gi||ee!=s.Ei)abort();
    fprintf(stderr,"%.5f %ld %ld %.9f %.9f %.6f %d %.6f %.6f %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",frac,iters,accepted,score(s.F()),score(BEST_F),1/(invT*scal),win.total,pressure/scal,s.cost*INV_B,met.tries,met.expanded,met.moves,met.ok,met.visited,met.leg,met.accept,met.reverts,met.total,met.removed,met.fan,met.quick);
    epoch++;
   }''')
 s=replace(s,'cur=BEST.p.empty()?cur:BEST;','''fprintf(stderr,"anneal %.9f %.6f\\n",exp(BEST_F)*100/U,elapsed());cur=BEST.p.empty()?cur:BEST;''')
 return s
if __name__=='__main__':compile_one('meter',meter(kagu()))
