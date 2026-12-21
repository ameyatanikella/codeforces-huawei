// Join two agents by removing both and reinserting them in adjacent
// slots. A query on the route's prefix sums locates a good joint slot.
// Other agents' windows are only used in the true acceptance check.
struct Joint {
 int L[505],R[505],nextL[505],nextR[505],whoL[505],whoR[505];
 int anchor[512];
 double norm,unit,scale;
 double arg[505],actual[505],oldOut[505],oldIn[505];
 void init(const State&s){
  unit=.001+38*min(.01,s.invQG);scale=1./unit;norm=INV_B*scale;
  for(int u=0;u<N;u++){
   int i=s.pos[u];arg[u]=double(s.PO[i]*PIN[u]-s.PP[i]*O[u])*norm;
   L[u]=nextL[u]=0;R[u]=nextR[u]=N;whoL[u]=whoR[u]=-1;
   for(int v:pred[u]){
    int x=s.pos[v]+1;
    if(x>L[u])nextL[u]=L[u],L[u]=x,whoL[u]=v;else nextL[u]=max(nextL[u],x);
   }
   for(int v:succ[u]){
    int x=s.pos[v];
    if(x<R[u])nextR[u]=R[u],R[u]=x,whoR[u]=v;else nextR[u]=min(nextR[u],x);
   }
   double h=0;if(i+1<N){int v=s.p[i+1];h=(sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v])*scale;}
   oldOut[u]=h;
  }
  for(int u=0;u<N;u++)oldIn[u]=s.pos[u]?oldOut[s.p[s.pos[u]-1]]:0.;
  for(int t=0;t<512;t++){
   ll best=1LL<<62;int a=0;
   for(int k=0;k<=N;k++){ll c=s.PO[k]*(511-t)-s.PP[k]*t;if(c<best)a=k,best=c;}
   anchor[t]=a;
  }
 }
 struct Features{
   double meeting,cut,avoid,proximity,hard,side,far,diag,low,high,slack,simple,tension;
 };
 inline Features prices(const State&s,int u,int v){
  int i=s.pos[u],j=s.pos[v],a=min(i,j),b=max(i,j);
  int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
  int x=max(L[u],whoL[v]==u?nextL[v]:L[v]);
  int y=min(whoR[u]==v?nextR[u]:R[u],R[v]);
  int f=x-(a<x)-(b<x),h=y-(a<y)-(b<y);
  int q=max(l,f),z=min(r,h);
  int conflict=max(0,q-z);
  int o=O[u]+O[v],p=PIN[u]+PIN[v];
  int k=anchor[(o*511+p/2)/(o+p)];
  k-=(a<k)+(b<k);
  if(q>z){q=l;z=r;}
  auto to=[&](int at){return at+(at>=a)+(at>=b-1);};
  auto jc=[&](int at){int at0=to(at);return double(s.PO[at0]*p-s.PP[at0]*o+(O[u]*PIN[v]-PIN[u]*O[v])*((i<j)-(i<at0)+(j<at0)))*norm-arg[u]-arg[v];};
  int c1=i-(i>j),c2=j-(j>i);
  double c=jc(clamp(k,q,z));
  double cU=jc(clamp(c2,q,z)),cV=jc(clamp(c1,q,z));
  c=min({c,cU,cV});
  double u0=jc(c2),v0=jc(c1);
  double d1=abs(c2-clamp(c2,q,z)),d2=abs(c1-clamp(c1,q,z));
  return {c,min(cU,cV),max(cU,cV),double(b-a-1),double(conflict),min(d1,d2),max(d1,d2),double(j<i),min(u0,v0),max(u0,v0),double(z-q),double(min(abs(c2-clamp(c2,l,r)),abs(c1-clamp(c1,l,r)))),double(q<=z?min(abs(c1-clamp(k,q,z)),abs(c2-clamp(k,q,z))):0)};
 }
} joint;
