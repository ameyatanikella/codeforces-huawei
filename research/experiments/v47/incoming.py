"""Maintain a moving reverse index of feasible joins under current displacement costs."""
from freeze import *
def moving(s,pricing=False):
 if pricing:s=market(s)
 s=sub(s,'// Each recursion level applies one rotation',r'''struct Reverse47{
 int base[505][12],nc[505];
 int mix=atoi(envs("REV","2")),period=atoi(envs("FREV","65536"));
 double cost=atof(envs("BEV",".84")),gap=atof(envs("GEV",".08"));
 void init(){
  memcpy(base,invQ,sizeof(base));memcpy(nc,nr,sizeof(nc));
 }
 void refresh(const State&s,double scale,double price){
  // Include the best static predecessors and candidates exposed by the latest
  // outgoing orders. Each pair occurs at most once in the retained list.
  double key[505][12];
  int pinned[505];
  for(int y=0;y<N;y++){
   nr[y]=pinned[y]=min(clamp(mix,0,invK-1),nc[y]);
   for(int t=0;t<nr[y];t++)invQ[y][t]=base[y][t];
  }
  auto add=[&](int x,int y){
   int i=s.pos[x],j=s.pos[y];
   if(i+1==j)return;
   bool f=i<j;
   int a=i+f,b=j-f;
   int u=WindowPenalty::distance(x,b),v=WindowPenalty::distance(y,a);
   if(min(u,v)>8)return;
   ll o=s.PO[j]-s.PO[i+1],p=s.PP[j]-s.PP[i+1];
   ll chargeX=o*PIN[x]-p*O[x],chargeY=p*O[y]-o*PIN[y];
   double r=price*INV_B;
   double fee=min(r*chargeX+u*(scale*gap),r*chargeY+v*(scale*gap));
   double score=sv(x,y)*s.invQG-.002*rv(x,y)-alpha*res[x]-cost*clamp(fee,-1.8*scale,2.8*scale);
   auto &n=nr[y];int k=min(n,invK-1);
   if(n==invK&&score<=key[y][k])return;
   for(int i=0;i<n;++i)if(invQ[y][i]==x)return;
   while(k>pinned[y]&&score>key[y][k-1])key[y][k]=key[y][k-1],invQ[y][k]=invQ[y][k-1],--k;
   key[y][k]=score;invQ[y][k]=x;n=min(invK,n+1);
  };
  for(int y=0;y<N;y++)for(int t=pinned[y];t<nc[y];t++)add(base[y][t],y);
  for(int x=0;x<N;x++)for(int t=0;t<min(10,PREFN[x]);t++)add(x,PREF[24*x+t]&65535);
 }
} index47;
// Each recursion level applies one rotation''')
 s=sub(s,'if(invK&&N>=50)prepareIncoming();','if(invK&&N>=50)prepareIncoming(),index47.init();')
 s=sub(s,'    refreshBad(s);','    if(shortlist&&mainPass&&!(iters&(index47.period-1)))index47.refresh(s,scale,price);\n    refreshBad(s);')
 return s
if __name__=='__main__':
 for p in (False,True):write('indexP' if p else 'indexF',counts(moving(batch(base()),p)))
