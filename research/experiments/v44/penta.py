from pathlib import Path
from profile import b,base
from branch import counts
import re
def change(s,config=None,check=False):
 code=Path('research/experiments/v44/penta.inc').read_text()
 opts=dict(BIAS=9,NOISE=.25,DEP=3,EXTRA=2,SPAN=64,CUT=2.5,BEGIN=.24,EVERY=4095)
 fields=''
 def val(k):
  nonlocal fields
  if config is not None:return str(config.get(k,opts[k]))
  y=opts[k];name='p44'+k
  if name not in fields:fields+='static const '+('int ' if type(y)==int else 'double ')+name+'='+('atoi'if type(y)==int else 'atof')+'(envs("P_'+k+'","'+str(y)+'"));\n'
  return name
 for k in opts:code=re.sub(r'\b'+k+r'\b',val(k),code)
 if check:
  code=code.replace('   m.dC=cost;','''   m.dC=cost;
   static int checked=0;
   if(++checked<=24000){
    vector<int> v=s.p;int k=m.a;
    for(int j=0;j<4;j++)
     for(int i=c[h.l[j]];i<c[h.h[j]];i++)v[k++]=s.p[i];
    ll g1,r1;fullGEi(v,g1,r1);
    if(k!=m.c+1||fullCost(v)!=s.cost+cost||g1!=s.Gi+m.dGi||r1!=s.Ei+m.dEi)abort();
    if(checked==24000)fprintf(stderr,"checked 24000\\n");
   }''')
  code=code.replace('  w.update(s,take,diff);','''  w.update(s,take,diff);
  int cost=0;
  for(int k=0;k<N;k++){
   int u=s.p[k];if(s.pos[u]!=k)abort();
   for(int v:pred[u])if(s.pos[v]>=k)abort();
   cost+=w.multiplier[u]*WindowPenalty::distance(u,k);
  }
  if(cost!=w.total)abort();''')
 s=s.replace('static void anneal(',fields+code+'\nstatic void anneal(')
 s=s.replace('   if(soft&&dual.mode&&frac>=dual.start', '''   static FiveCuts pc;
   if(soft&&frac>='''+val('BEGIN')+'''&&!(iters&'''+val('EVERY')+''')&&pc.drive(s,win,pivotRng,invT,price,pressure)){
    '''+('++x44;'if '++n44;'in s else '')+'''accepted++;if(!win.total)offerBest(s);
   }
   if(soft&&dual.mode&&frac>=dual.start''')
 return s
if __name__=='__main__':
 (b/'penta.cpp').write_text(change(counts(base())))
 (b/'penta_check.cpp').write_text(change(counts(base()),dict(EVERY=511,CUT=100),True))
