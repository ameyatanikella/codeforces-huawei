"""Estimate the saving lost by making two jobs move together when they want opposite shifts."""
from common import *
sys.path.insert(1,str(d.parent/'v46'))
from batch import batch
from market_build import market
def both(s,pricing=True):
 if pricing:s=market(s)
 else:
  s=sub(s,'  if(z<low)g=k,low=z;','  z-=.56*(res[x]+bid[y]);\n  if(z<low)g=k,low=z;')
 s=sub(s,'static int nextK,stepK;',r'''static int nextK,stepK;
struct Conflict47{
 double displacement[505],size=atof(envs("C47",".5")),reach=atof(envs("D47",".042"));
 int method=atoi(envs("K47","0"));
 void update(const State&s,double scale){
  for(int i=0;i<N;i++){
   int x=s.p[i],d=max(2,int(N*reach));
   int a=min(i,max(lo[x],i-d)),b=max(i,min(hi[x],i+d));
   double early=((s.PO[i]-s.PO[a])*PIN[x]-(s.PP[i]-s.PP[a])*O[x])*INV_B;
   double late=((s.PP[b+1]-s.PP[i+1])*O[x]-(s.PO[b+1]-s.PO[i+1])*PIN[x])*INV_B;
   displacement[x]=size*clamp(max(0.,early)-max(0.,late),-2.*scale,2.*scale);
  }
 }
 double fee(int x,int y){
  double a=displacement[x],b=displacement[y];
  if(method==1)return max(0.,min(-a,b));
  if(method==2)return max(0.,max(-a,b));
  return .5*(abs(a)+abs(b)-abs(a+b));
 }
} friction47;''')
 s=sub(s,'    refreshBad(s);','    if(mainPass&&shortlist&&!(iters&32767))friction47.update(s,scale);\n    refreshBad(s);')
 s=sub(s,'  if(z<low)g=k,low=z;', '  z-=friction47.fee(x,y);\n  if(z<low)g=k,low=z;')
 s=sub(s,'     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','     return q+friction47.fee(x,y)-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);')
 return s
if __name__=='__main__':
 for p in (True,False):write('crossed' if p else 'force',counts(both(batch(base()),p)))
