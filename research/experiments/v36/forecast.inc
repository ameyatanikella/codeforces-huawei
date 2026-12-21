// Compute position-aware marginals of a path with relaxed visit counts.
// The current order supplies a displacement approximation and ensures
// that an allowed route through the time layers always exists.
struct Forecast{
 static constexpr int M=505,D=28;
 struct Arc{int v;double w,mass;};
 struct List{int n;Arc a[D];};
 List row[M];
 double gate[M][M],pay[M][M],beta[M][M],prior[M][M],shift[M],norm[M];
 int reach=atoi(envs("LOCAL","86")),passes=atoi(envs("PASSES","4")),samples=atoi(envs("CYCLES","3"));
 int known[M],trust0[M],npos[M],logN=0;
 double temp=atof(envs("BOLTZ",".163")),step=atof(envs("RELAX",".73"));
 double cash=atof(envs("COIN",".63")),soft=atof(envs("FEE",".118")),fee=atof(envs("SHIFT",".23"));
 double mix=atof(envs("OFF","-.07")),on=atof(envs("ON",".12")),strength=atof(envs("MIX",".152"));
 double memory=atof(envs("REC",".2")),speed=atof(envs("MOVE","1."));
 double work=0;
 void update(const State&s){
  double started=elapsed();
  int n=N;
  double scale=.001+38*min(.01,s.invQG),theta=1./temp;
  auto exp0=[&](double q){return exp(clamp(q*theta,-17.,9.));};
  for(int i=0;i<n;i++){
   int k=s.pos[i];double inv=INV_B/scale;
   int l0=max(0,k-reach),r0=min(N-1,k+reach);
   int left=-1,right=N;
   for(int v:pred[i])left=max(left,s.pos[v]);
   for(int v:succ[i])right=min(right,s.pos[v]);
   double r=fee/max(1,reach);
   for(int t=0;t<n;++t){
    if(t<l0||t>r0){gate[t][i]=0;continue;}
    int dis=max({0,lo[i]-t,t-hi[i],left+1-t,t+1-right});
    double z=((s.PO[t]-s.PO[k])*PIN[i]-(s.PP[t]-s.PP[k])*O[i])*inv;
    gate[t][i]=exp0(-cash*clamp(z,-2.,3.)-soft*min(15,dis)-r*abs(k-t));
   }
   shift[i]=1.;norm[i]=exp0(-res[i]/scale);
   beta[n][i]=norm[i];
   auto&z=row[i];z.n=0;int orig=s.at(k+1);
   auto arc=[&](int j){
    double value=(sv(i,j)*s.invQG-.002*rv(i,j)-res[i]-bid[j])/scale;
    z.a[z.n++]={j,exp0(value+(j==orig?mix:0.)),0.};
   };
   if(orig>=0)arc(orig);
   for(int j:preferred[i])if(j!=orig)arc(j);
  }
  for(int it=0;it<passes;it++){
   for(int k=n-1;k>0;k--){
    double mx=1.e-95;
    for(int i=0;i<n;i++)pay[k][i]=beta[k+1][i]*gate[k][i]*shift[i];
    for(int i=0;i<n;i++){
     if(gate[k-1][i]==0.){beta[k][i]=0.;continue;}
     auto&r=row[i];double sum=0;
     for(int j=0;j<r.n;j++)sum+=r.a[j].w*pay[k][r.a[j].v];
     beta[k][i]=sum;mx=max(mx,sum);
    }
    for(int i=0;i<n;i++)beta[k][i]/=mx;
   }
   double f=1.e-160,visits[M]={},prob[M];
   for(int i=0;i<n;i++)f+=(prob[i]=exp0(-bid[i]/scale)*shift[i]*gate[0][i]*beta[1][i]);
   for(int i=0;i<n;i++)visits[i]=(prob[i]/=f);
   bool final=it+1==passes;
   for(int k=1;k<n;k++){
    double dest[M]={};double total=1.e-140;
    for(int i=0;i<n;i++){
     if(prob[i]<1.e-26||beta[k][i]<1.e-95)continue;
     auto&r=row[i];double share=prob[i]/beta[k][i];
     for(int j=0;j<r.n;j++){
      auto&a=r.a[j];
      dest[a.v]+=share*a.w;
     }
    }
    for(int i=0;i<n;i++)total+=(dest[i]*=pay[k][i]);
    if(final){
     for(int i=0;i<n;i++){
      if(prob[i]<1.e-26||beta[k][i]<1.e-95)continue;
      auto&r=row[i];double share=prob[i]/(beta[k][i]*total);
      for(int j=0;j<r.n;j++){
       auto&a=r.a[j];
       a.mass+=share*a.w*pay[k][a.v];
      }
     }
    }
    for(int i=0;i<n;i++)visits[i]+=(prob[i]=dest[i]/total);
   }
   for(int i=0;i<n;i++){
    shift[i]=clamp(shift[i]*pow(clamp(visits[i],.03,12.),-step),1.e-6,1.e6);
    if(!final)continue;
    auto&r=row[i];double old=logN?memory:0.;
    for(int j=0;j<r.n;j++){
     auto&a=r.a[j];double weight=log1p(49*a.mass/max(.1,visits[i]));
     prior[i][a.v]=old*prior[i][a.v]+(1.-old)*strength*weight;
    }
   }
  }
  logN++;work+=elapsed()-started;
 }
 void run(const State&s,double frac){
  if(logN<samples&&frac>=on+(.89-on)*logN/max(samples-.3,1.))update(s);
 }
} forecast;
