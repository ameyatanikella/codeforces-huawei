// The path periodically changes orientation. Accumulate evidence in
// the direction in which the order will finally be printed.
struct Episodes{
 struct Evidence{int seen,episodes,latest,incumbent;};
 Evidence history[505][505]={};
 float planned[505][505];
 double sum[505]={},squares[505]={},mid[505],var[505];
 int observations=0,updates=0;
 void observe(const State&s){
  ++observations;
  for(int i=0;i<N;i++){
   int j=mirrored?N-1-i:i;
   int u=s.p[j];sum[u]+=i;squares[u]+=i*i;
   if(i){
    int prev=j+(mirrored?1:-1);
    auto &h=history[s.p[prev]][u];
    if(h.seen==0||h.latest!=observations-1)++h.episodes;
    ++h.seen;h.latest=observations;
    if(!BEST.p.empty())++history[BEST.p[prev]][BEST.p[j]].incumbent;
   }
  }
 }
 void index(){
  for(int u=0;u<N;u++){
   mid[u]=sum[u]/observations;
   var[u]=max(0.,squares[u]/observations-mid[u]*mid[u]);
  }
 }
 Calendar::Row features(const State&s,int a,int b,double prior,double f)const{
  const auto&h=history[a][b];
  int u=mirrored?b:a,v=mirrored?a:b;
  int i=s.pos[u]+1,j=s.pos[v],d=abs(i-j);
  double gain=sv(u,v)*s.invQG-.002*rv(u,v);
  double x=(gain-res[u]-bid[v])/scal;
  double h0=double(h.seen)/observations,h1=double(h.incumbent)/observations;
  double h2=double(h.episodes)/(h.episodes+2.);
  double sd=sqrt(4.+var[a]+var[b])/N;
  double dif=abs(mid[b]-mid[a]-1.)/N;
  double z=min(6.,dif/sd);
  ll p=s.PP[i]-s.PP[j],o=s.PO[i]-s.PO[j];
  double ca=(o*PIN[v]-p*O[v])*INV_B/scal,cb=(p*O[u]-o*PIN[u])*INV_B/scal;
  auto dist=[&](int x,int k){return min(1.,.08*max(0,max(lo[x]-k,k-hi[x])));};
  ca=clamp(ca,-1.,3.)+dist(v,i-(i>j));
  cb=clamp(cb,-1.,3.)+dist(u,j-(i<=j));
  double logit=log((prior+.00001)/(1.00001-prior));
  double t[]={1.,logit,prior,sqrt(prior),h0,h1,h2,double(h.seen!=0),double(h.latest==observations),sqrt(h0),sqrt(h1),f*h0,f*h2,
   x,min(.0,x),sd,dif,z,z*sd,double(d)/N,min(d,50)*.02,min(ca,cb),max(ca,cb),logit*f};
  static_assert(sizeof(t)==sizeof(double)*Calendar::K);
  Calendar::Row r;for(int j=0;j<Calendar::K;j++)r[j]=float(t[j]);return r;
 }
} episodes;
