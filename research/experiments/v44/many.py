from pathlib import Path
from profile import b,base
from branch import counts
import re
def alter(s,config=None,check=False):
 code=Path('research/experiments/v44/many.inc').read_text()
 opts=dict(BIAS=12,SPAN=72,LOOK=14,SIDE=6,DEG=5,CUTOFF=1.35,NOISE=.35,LIMIT=1000,LOW=5,HIGH=9,TOLL=.65,CAP=.83,BEGIN=.28,EVERY=8191)
 fields=''
 def val(k):
  nonlocal fields
  if config is not None:return str(config.get(k,opts[k]))
  y=opts[k];name='m44'+k
  if name not in fields:fields+='static const '+('int ' if type(y)==int else 'double ')+name+'='+('atoi'if type(y)==int else 'atof')+'(envs("M_'+k+'","'+str(y)+'"));\n'
  return name
 for k in opts:code=re.sub(r'\b'+k+r'\b',val(k),code)
 if check:
  code=code.replace('   m.dC=cost;','''   m.dC=cost;
   static int checked=0;
   if(++checked<=24000){
    vector<int> v=s.p;int k=m.a;
    for(int j=0;j<n-1;j++)
     for(int i=ix[j];i<d[j];i++)v[k++]=s.p[i];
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
 if '++n44;' in s:
  code=code.replace(' int stamp=0;', ' int stamp=0,hits[14]={};').replace('  if(!bestlen)return false;','  hits[bestlen]++;if(!bestlen)return false;')
  code=code.replace('struct Cascade{','struct Cascade{\n ~Cascade(){fprintf(stderr,"accepted %d %d %d %d %d %d\\n",stamp,hits[3],hits[5],hits[7],hits[9],hits[11]);}')
 s=s.replace('static void anneal(',fields+code+'\nstatic void anneal(')
 s=s.replace('   if(soft&&dual.mode&&frac>=dual.start', '''   static Cascade pc;
   if(soft&&frac>='''+val('BEGIN')+'''&&!(iters&'''+val('EVERY')+''')&&pc.probe(s,win,pivotRng,invT,price,pressure)){
    '''+('++x44;'if '++n44;'in s else '')+'''accepted++;if(!win.total)offerBest(s);
   }
   if(soft&&dual.mode&&frac>=dual.start''')
 return s
if __name__=='__main__':
 (b/'many.cpp').write_text(alter(counts(base())))
 (b/'many_check.cpp').write_text(alter(counts(base()),dict(EVERY=1023,CAP=5.,TOLL=20.,HIGH=11),True))
