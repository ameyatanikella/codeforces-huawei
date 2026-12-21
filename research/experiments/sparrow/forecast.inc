// Score a possible adjacency u -> v using the current route, including
// displacement of both agents and the cost to meet between their slots.
struct Forecast{
 double rate,unit,inv;
 int left[505],right[505],best[505];
 void prepare(const State&s){
  unit=.001+38*min(.01,s.invQG);rate=INV_B/unit;inv=s.invQG/unit;
  for(int u=0;u<N;u++){
   int l=lo[u],h=hi[u];
   for(int v:pred[u])l=max(l,s.pos[v]+1);
   for(int v:succ[u])h=min(h,s.pos[v]-1);
   left[u]=l;right[u]=h;
   ll low=numeric_limits<ll>::max();
   int k0=s.pos[u];
   for(int k=l;k<=h;k++){
    ll z=s.PO[k]*PIN[u]-s.PP[k]*O[u];
    if(z<low)low=z,k0=k;
   }
   best[u]=k0;
  }
 }
 static constexpr int F=36;
 struct Item{float x[F];};
 Item row(const State&s,int u,int v)const{
  int i=s.pos[u],j=s.pos[v],p=s.at(j-1),y=s.at(i+1);
  double earn=inv*sv(u,v),risk=-.002*rv(u,v)/unit,reg=earn+risk-(res[u]+bid[v])/unit;
  double lost=p<0?0.:inv*sv(p,v)-(.002*rv(p,v)+res[p])/unit;
  double margin=lost-(p<0?0.:bid[v]/unit);
  int f=j-(i<j),g=i+(i<j);
  int a=WindowPenalty::distance(u,f),h=WindowPenalty::distance(v,g);
  double far=abs(j-i-1);
  auto pay=[&](int z,int k){
   return ((s.PO[k]-s.PO[s.pos[z]])*PIN[z]-(s.PP[k]-s.PP[s.pos[z]])*O[z])*rate;
  };
  double pu=pay(u,j),pv=pay(v,i+1);
  int x=max({0,left[u]-f,f-right[u]}),d=max({0,left[v]-g,g-right[v]});
  auto pred=[&](int z,int l,int k){
   int n=0;
   if(k<l){for(int q: ::pred[z])n+=s.pos[q]>=k;}
   else{for(int q:succ[z])n+=s.pos[q]<=k;}
   return n;
  };
  int tu=pred(u,i,f),tv=pred(v,j,g);
  int min0=max(lo[u],lo[v]-1),max0=min(hi[u],hi[v]-1);
  int low=max(left[u],left[v]-1),high=min(right[u],right[v]-1);
  double joint=10,cheap=10,trend=10;
  if(min0<=max0){
   for(int k:{i,j-1,(i+j)/2,best[u],best[v],low,high}){
    k=clamp(k,min0,max0);
    double r=pay(u,k)+pay(v,k+1),z=max({0,low-k,k-high})*.034;
    cheap=min(cheap,r);
    joint=min(joint,r+z);
    trend=min(trend,r+.003*(abs(k-i)+abs(k+1-j))+.7*z);
   }
  }
  double lowcost=min(pu,pv),move=min(pu+.095*a,pv+.095*h);
  auto cut=[&](double c){return clamp(c,-.5,1.2);};
  auto clip=[&](double c){return min(c,1.);};
  double q[36]={
   earn,risk,reg,max(0.,reg),lost,margin,clip(tax[u][v]/unit),
   cut(pu),cut(pv),cut(lowcost),max(0.,cut(lowcost)),cut(move),max(0.,cut(move)),
   clip(far/60),far/N,double(far<=11),double(i>j),double(v==preferred[u].front()),
   clip(a*.1),clip(h*.1),clip(.12*min(a,h)),clip(.1*min(x,d)),
   clip(.35*tu),clip(.35*tv),clip(.35*min(tu,tv)),double(low>high),
   cut(cheap),cut(joint),max(0.,cut(joint)),cut(trend),max(0.,cut(trend)),
   clip((.5+max(0,low-high))*.05),double(isAnc(v,u)),clip(far/12),
   clip(abs(best[u]+1-best[v])/40.),clip(abs(best[v]-j)/40.)
  };
  Item t;
  for(int k=0;k<F;k++)t.x[k]=q[k];
  return t;
 }
} forecast;
