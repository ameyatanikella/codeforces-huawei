from thin import *
def levy(z=None, settings=None):
 z=z or lean()
 mode,magnitude,limit,adjust=settings or ('atoi(envs("MODE","1"))','atof(envs("WT",".50"))','atof(envs("CAP",".52"))','atof(envs("FIX",".4"))')
 z=one(z,"static bool retried;",'''// When a rotation moves a customer away from its preferred slot it
// can recover some of the charge in the next step by repositioning it.
// This is only for choosing which new join to treat as provisional.
struct Displacement{
 int mode;double weight,cap,adjust;
 struct Quote{
  double l=0,m=0,r=0;
 };
 inline Quote change(const State&s,const Move&v,double price)const{
  int a=v.a,b=v.b,d=v.c+1;
  ll oa=s.PO[b]-s.PO[a],pa=s.PP[b]-s.PP[a],ob=s.PO[d]-s.PO[b],pb=s.PP[d]-s.PP[b];
  auto right=[&](int u){return ob*PIN[u]-pb*O[u];};
  auto left=[&](int u){return pa*O[u]-oa*PIN[u];};
  ll x=left(s.p[b]),y=left(s.p[d-1]),z=right(s.p[a]),t=right(s.p[b-1]);
  double q=weight*price*INV_B;
  auto f=[&](ll u){return min(cap*scal,q*max(0LL,u));};
  return {f(x),f(max(y,z)),f(t)};
 }
} levy;
static bool retried;''')
 z=one(z,' nextK=30;stepK=5;',f''' levy.mode={mode};levy.weight={magnitude};levy.cap={limit};levy.adjust={adjust};
 nextK=30;stepK=5;''')
 z=one(z," turn(s,w,m,v);room-=v*pressure;",''' Displacement::Quote fee;
 if(levy.mode&1)fee=levy.change(s,m,price);
 turn(s,w,m,v);room-=v*pressure;''')
 z=one(z,' auto inspect=[&](int k){',' auto inspect=[&](int k,double bonus=0.){')
 z=one(z,'  if(z<low)g=k,low=z;', '  z-=bonus;if(z<low)g=k,low=z;')
 z=one(z,'  inspect(k);','  inspect(k,t==0?fee.l:t==1?fee.m:fee.r);')
 z=one(z,'''    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    gain+=min(ceiling,weightR*opt);''','''    double opt;
    if(levy.mode&2){
     auto bill=levy.change(s,h,price);
     int ia=L?s.p[L-1]:N,ib=s.p[C-1],ic=s.p[D-1];
     int ja=s.p[L],jb=s.p[C],jc=D<N?s.p[D]:N;
     opt=max({weak(ia,jb)+bill.l,weak(ic,ja)+bill.m,weak(ib,jc)+bill.r});
    }else opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});
    gain+=min(ceiling,weightR*opt);''')
 z=one(z,'  bool accept=key>=boundary;', '''  if(levy.mode&4){
   auto bill=levy.change(s,m,price);
   double dev=max({d0+bill.l/scal,d1+bill.r/scal,d2+bill.m/scal});
   key+=levy.adjust*(dev-h);
  }
  bool accept=key>=boundary;''')
 return z
if __name__=='__main__':build('levy',trial(levy()))
