from pathlib import Path
from profile import b,base
from branch import counts
import re
def change(s,params=None,check=False):
 src=Path('research/experiments/v44/bridge.inc').read_text()
 opts=dict(BIAS=9,ROWS=7,LEN=3,K=6,NEAR=1,NOISE=.34,EVERY=511,BEGIN=.12)
 fields=''
 def val(k):
  nonlocal fields
  if params is not None:return str(params.get(k,opts[k]))
  y=opts[k];name='b44'+k
  if name not in fields:fields+='static const '+('int ' if type(y)==int else 'double ')+name+'='+('atoi'if type(y)==int else 'atof')+'(envs("J_'+k+'","'+str(y)+'"));\n'
  return name
 for k in opts:src=re.sub(r'\b'+k+r'\b',val(k),src)
 if check:
  src=src.replace('    double raw=', '''    static int checked=0;
    if(++checked<=30000){
     vector<int> pp;
     for(int z0=0;z0<=N;z0++){
      if(z0==k){pp.insert(pp.end(),s.p.begin()+a,s.p.begin()+b);pp.insert(pp.end(),s.p.begin()+c,s.p.begin()+d);}
      if(z0<N&&(z0<a||z0>=b)&&(z0<c||z0>=d))pp.push_back(s.p[z0]);
     }
     ll g1,r1;fullGEi(pp,g1,r1);
     if(int(pp.size())!=N||fullCost(pp)!=s.cost+dc||g1!=s.Gi+gain||r1!=s.Ei+risk)abort();
     if(checked==30000)fprintf(stderr,"checked 30000\\n");
    }
    double raw=''')
  src=src.replace(' w.update(s,h,diff);',''' w.update(s,h,diff);
 int pcheck=0;
 for(int i=0;i<N;i++){
  int a=s.p[i];if(s.pos[a]!=i)abort();
  for(int v:pred[a])if(s.pos[v]>=i)abort();
  pcheck+=WindowPenalty::distance(a,i)*w.multiplier[a];
 }
 if(pcheck!=w.total)abort();''')
 s=s.replace('static void anneal(',fields+src+'\nstatic void anneal(')
 s=s.replace('  if(shortlist&&iters%GRate==0){','''  if(soft&&fraction>='''+val('BEGIN')+'''&&!((iters+11)&'''+val('EVERY')+''')){
   if(bridge(s,win,pivotRng,invT,price,pressure)){
    ++accepted;'''+('++x44;'if '++n44;' in s else '')+'''if(!win.total)offerBest(s);
   }
  }
  if(shortlist&&iters%GRate==0){''')
 return s
if __name__=='__main__':
 (b/'bridge.cpp').write_text(change(counts(base())))
 (b/'bridge_check.cpp').write_text(change(counts(base()),dict(EVERY=63),True))
