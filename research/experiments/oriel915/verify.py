"""Check live soft and hard feasibility invariants during development builds."""
from build import *
from concurrent.futures import ThreadPoolExecutor
def inject(z,name):
 expr='''
   if(soft){
    if(s.cost>B||s.cost!=fullCost(s.p))abort();
    ll g,r;fullGEi(s.p,g,r);
    if(g!=s.Gi||r!=s.Ei)abort();
    int bill=0;
    for(int k=0;k<N;k++){
     int v=s.p[k];
     if(v<0||v>=N||s.pos[v]!=k||s.PO[k+1]!=s.PO[k]+O[v]||s.PP[k+1]!=s.PP[k]+PIN[v])abort();
     if(!win.freeAll){
      int x=win.multiplier[v]*WindowPenalty::distance(v,k);
      if(x!=win.D[k]||k-hi[v]!=win.HIK[k]||lo[v]-k!=win.LOK[k])abort();
      bill+=x;
      if(win.total&&bill!=win.prefix[k+1])abort();
     }
     for(int u:succ[v])if(s.pos[u]<=k)abort();
    }
    if(win.total!=bill)abort();
    if(!BEST.p.empty()&&(!validOrder(BEST.p)||BEST.cost!=fullCost(BEST.p)||fabs(BEST.F()-scoreF(BEST.p))>1.e-10))abort();
   }
'''
 if 'struct Parcels{' in z:expr+='''
   if(parcels.active){
    for(int i=0;i<parcels.count;i++){
     auto&q=parcels.group[i];int j=s.pos[q.h];
     if(j+q.num>N||s.p[j+q.num-1]!=q.t)abort();
     if(s.PP[j+q.num]-s.PP[j]!=q.p||s.PO[j+q.num]-s.PO[j]!=q.o)abort();
     for(int t=j;t<j+q.num;t++)if(parcels.id[s.p[t]]!=i)abort();
    }
   }
'''
 z=one(z,'   double t=elapsed();\n   tick=',expr+'\n   double t=elapsed();\n   tick=')
 if 'struct Splice{' in z:
  z=one(z,'   if(paid){accepted++;tide.record(s);','''   if(paid){
    if(fullCost(s.p)!=s.cost||fabs(scoreF(s.p)-s.F())>1.e-10)abort();
    accepted++;tide.record(s);''')
 return z
def main(name):
 z=(B/(name+'.cpp')).read_text()
 build(name+'check',inject(z,name),['-fsanitize=undefined','-fno-sanitize-recover=all','-D_GLIBCXX_ASSERTIONS'])
if __name__=='__main__':
 with ThreadPoolExecutor(5) as pool:list(pool.map(main,sys.argv[1:]))
