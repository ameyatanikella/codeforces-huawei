static double logit[505][505],offsetP[505],logO[505],scarce[505],inc[505],outc[505];
static double norm;
static void descriptors(){
 norm=1./(.001+38./QG_EST);
 for(int u=0;u<N;u++){
  offsetP[u]=min_element(prof[u]+lowP[u],prof[u]+highP[u]+1)-prof[u];
  logO[u]=log((O[u]+.1)/(PIN[u]+.1));
  scarce[u]=log1p(hi[u]-lo[u]);
  inc[u]=outc[u]=-20;
  for(int v=0;v<N;v++){
   inc[u]=max(inc[u],norm*(weight[v][u]-res[v]));
   outc[u]=max(outc[u],norm*(weight[u][v]-bid[v]));
  }
 }
}
using Vec=array<float,21>;
static Vec features(int u,int v){
 auto m=[](double x){return float(clamp(x,-6.,6.));};
 double z=(sv(u,v)/QG_EST-.002*rv(u,v))*norm,t=tax[u][v]*norm;
 double x=(weight[u][v]-res[u]-bid[v])*norm;
 double a=(weight[u][v]-bid[v])*norm-outc[u],b=(weight[u][v]-res[u])*norm-inc[v];
 double e=offsetP[u]-offsetP[v],l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
 double du=(hi[u]+lo[u]-hi[v]-lo[v])/double(N);
 return {m(z),m(rv(u,v)),m(x),m(t),m(sqrt(max(0.,t))),m(a),m(b),m(a>=-1e-10),m(b>=-1e-10),m(log(1+r-l)),m(log(1+abs(e))),m(abs(du)),m(du),m(e/N),m(abs(logO[u]-logO[v])),m(logO[u]-logO[v]),m(inc[v]),m(outc[v]),m(scarce[v]),m(sqrt(abs(a))),m(sqrt(abs(b)))};
}
