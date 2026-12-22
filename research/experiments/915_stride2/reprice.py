from pathlib import Path
import sys
d=Path(__file__).parent
s=(d.parent/'915_chain_throughput/reuse.cpp').read_text()
def update(s,mode):
 code='''// Mirror the outgoing search's displacement and opportunity costs
// on incoming arcs. Keep the same candidate pool across refreshes.
static void reorder(const State&s,int v){
 int j=s.pos[v]; double price[12];
 for(int a=0;a<nr[v];a++){
  int u=invQ[v][a],i=s.pos[u],p=s.at(i+1);
  double value=weight[u][v]-alpha*res[u];
  double lost=p<0?0:sv(u,p)*s.invQG-.002*rv(u,p)-bid[p]-res[u];
  int left=i<j;
  ll o=s.PO[j]-s.PO[i+1],q=s.PP[j]-s.PP[i+1];
  double x=(O[v]*q-PIN[v]*o)*INV_B/scal;
  double y=(o*PIN[u]-q*O[u])*INV_B/scal;
  double fee=min(x+.11*WindowPenalty::distance(v,i+left),y+.11*WindowPenalty::distance(u,j-left));
  value-=scal*(.27*clamp(fee,-.45,1.1)+.12*abs(i-j)/N)+.52*lost;
  if(p==v)value-=4*scal;
  int k=a;
  while(k&&price[k-1]<value)price[k]=price[k-1],invQ[v][k]=invQ[v][k-1],--k;
  price[k]=value;invQ[v][k]=u;
 }
}
'''
 if mode=='light':code=code.replace('.27*clamp(fee,-.45,1.1)+.12*abs(i-j)/N)+.52*lost','.09*clamp(fee,-.45,1.1)+.05*abs(i-j)/N)+.21*lost')
 return s.replace('static inline void turn(',code+'static inline void turn(').replace('     rerank(s,u);','     reorder(s,u);reorder(s,(u+1)%N);rerank(s,u);')
def skip(s):
 return s.replace('   else i=s.pos[invQ[v][z-limit]]+1;', '''   else{
    int a=z-limit;
    if(invQ[v][a]==u&&nr[v]>n)a=n;
    i=s.pos[invQ[v][a]]+1;
   }''')
v={'inflow':update(s,'full'),'light':update(s,'light'),'skip':skip(s)}
from build import build
build(v,sys.argv[1:])
