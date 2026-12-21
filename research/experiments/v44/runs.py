from pathlib import Path
import re
from profile import base,b
from branch import counts
def alter(s,cfg=None,check=False):
 opts=dict(EVERY=4095,START=.24,STOP=.98,WIDTH=3,CAP=.82,SPAN=31,EXTRA=3,LOOK=14,BIAS=10,LIMIT=192,TEMP=1.45,NOISE=.32,RUNS=5,MINCUT=4,MAXCUT=14)
 fields='' if cfg is not None else ''.join('static const '+('int ' if type(d)==int else 'double ')+'Z44'+k+'='+('atoi'if type(d)==int else 'atof')+'(envs("Z_'+k+'","'+str(d)+'"));\n'for k,d in opts.items())
 def v(k):return 'Z44'+k if cfg is None else str(cfg.get(k,opts[k]))
 code=Path('research/experiments/v44/runs.inc').read_text()
 for k in opts:code=re.sub(r'\b'+k+r'\b',v(k),code)
 if check:
  code=code.replace('    if(changed+1<','''    static int compared;
    if(++compared<=18000){
     vector<int> r=s.p;
     copy_n(seq,k,r.begin()+l);
     ll g1,e1;fullGEi(r,g1,e1);
     if(g1!=s.Gi+m.dGi||e1!=s.Ei+m.dEi||fullCost(r)!=s.cost+m.dC)abort();
     int z=0,p[505];double offset=credit+share[k]-share[prev];
     if(abs(offset)>1.e-8)abort();
     for(int a=0;a<N;a++){
      int u=r[a];p[u]=a;z+=w.multiplier[u]*WindowPenalty::distance(u,a);
     }
     for(int u:r)for(int v:pred[u])if(p[v]>=p[u])abort();
     if(z!=w.total+pay)abort();
     if(compared==18000)fprintf(stderr,"checked 18000\\n");
    }
    if(changed+1<''')
  code=code.replace('  w.update(s,take,diff);','''  w.update(s,take,diff);
  int z=0;
  for(int a=0;a<N;a++){
   int u=s.p[a];if(s.pos[u]!=a)abort();
   z+=w.multiplier[u]*WindowPenalty::distance(u,a);
   if(w.total&&w.prefix[a+1]!=z)abort();
  }
  if(z!=w.total)abort();''')
 if '++n44;'in s:
  code=code.replace(' using U=uint64_t;', ''' using U=uint64_t;
 int lengths[65]={},hops[65]={},ntr=0,stop=0,chosen=0,seen=0,feas=0;
 ~Tangle(){
  fprintf(stderr,"tangle %d %d %d %d",ntr,stop,seen,feas);
  for(int x:hops)fprintf(stderr," %d",x);
  fprintf(stderr,"\\n");
 }''').replace('    if(changed+1<','    ++seen;if(changed+1<').replace('    score+=','    ++feas;score+=').replace('length=k;best=score;', 'chosen=changed+1;length=k;best=score;').replace('  if(!length)return false;', '''  ++ntr;stop+=budget<=0;if(!length)return false;
  ++hops[chosen];++lengths[length];''')
 s=s.replace('static void anneal(',fields+code+'\nstatic void anneal(')
 s=s.replace('   if(soft&&dual.mode&&frac>=dual.start', '''   static Tangle runs;
   if(soft&&frac>='''+v('START')+'''&&frac<'''+v('STOP')+'''&&!(iters&'''+v('EVERY')+''')&&runs.search(s,win,pivotRng,invT,price,pressure)){
    '''+('++x44;'if '++n44;'in s else '')+'''accepted++;if(!win.total)offerBest(s);
   }
   if(soft&&dual.mode&&frac>=dual.start''')
 return s
if __name__=='__main__':
 (b/'runs.cpp').write_text(alter(counts(base())))
 (b/'runs_check.cpp').write_text(alter(counts(base()),dict(SPAN=20,WIDTH=4,EVERY=255,CAP=3.6,LIMIT=400),True))
