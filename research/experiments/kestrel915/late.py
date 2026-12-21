from build import *
def recover(z):
 z=change(z,'double nextMerge=.625;', '''double nextMerge=.625;
 double retryAt=.61,prevBest=-1.e20,ceiling=1.e9;
 int stale=0;''')
 z=change(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   double temp=T0*pow(Tend/T0,frac)*exp(adj);
   if(soft&&frac>=retryAt&&frac<.976&&!BEST.p.empty()){
    retryAt=frac+.034;
    stale=BEST_F>prevBest+1.e-8?0:stale+1;
    prevBest=BEST_F;
    // Late in a stalled epoch, start a new excursion from a legal
    // route. Keep the proposal archive but discard window debt.
    double deficit=BEST_F-s.F()+pressure*win.total;
    if((stale>=2||frac>.9)&&deficit>temp*(frac>.87?3.:10.)){
     s=BEST;win.total=0;win.init(s);
     high=-1.e20;stale=0;
     if(frac>.8)adj-=.11;
    }
    ceiling=min(ceiling,temp);
   }
   if(frac>.81&&shortlist)temp=min(temp,ceiling*(1.26-2.5*(frac-.81)));
   invT=1.0/temp;''')
 return z
def bound(z):
 z=change(z,'   if(rem+pressure*d<=bound)continue;', '''   if(rem+pressure*d<=bound)continue;
   // Bound the largest credit left on any new link before testing
   // the intervening windows. The final test uses the actual penalty.
   if(depth&&rem+pressure*d<=0){
    auto weak=[&](int x,int y){
     if(x==N||y==N)return 0.;
     unsigned e=junction[x][y];
     return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
    };
    double room2=rem+pressure*d+weightR*max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    if(room2+1e-11<=(branch?second:best))continue;
   }''')
 return z
def select(z):
 z=change(z,'double boundary=-0.9926;', '''double boundary=-0.9926;
 double success=.2,load=.5;
 void learn(bool ok,int count){
  success+=.002*(ok-success);
  load+=.002*(min(6,count)-load);
 }''')
 z=change(z,'boundary=clamp(boundary+.0022*(accept-(.72*(.45+frac))*paid)', 'boundary=clamp(boundary+.0022*(accept-(.72*(.45+frac))*clamp(.52+1.9*success-.06*load,.32,1.25)*paid)')
 z=change(z,'static bool retried;', 'static bool retried;static int expansions;')
 z=change(z,'if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retried=false,expansions=0;')
 z=change(z,'turn(s,w,m,v);room-=v*pressure;', '++expansions;turn(s,w,m,v);room-=v*pressure;')
 z=change(z,'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);filter0.learn(ok,expansions);if(ok){')
 return z
def slim(z):return z.replace('limitR=.50','limitR=.34')
def compose(name):
 z=base()
 for step in name.split('_'):z=globals()[step](z)
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:build(name,compose(name))
