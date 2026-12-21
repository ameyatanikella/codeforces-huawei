// Recent transitions supply a distribution of the positions where two
// jobs met. Track its mean as well as the motion of each job. The latter
// still supplies a direction for a pair which has never been consecutive.
struct Placement {
 static constexpr int W=24;
 int n=0,it=0;
 int16_t logp[W][505],sum[505][505];
 uint8_t count[505][505];
 double mean[505],var[505];
 void sample(const State&s){
  auto&p=logp[it];it=(it+1)%W;
  bool replace=n==W;
  if(replace){
   for(int k=1;k<N;++k){
    int u=p[k-1],v=p[k];
    --count[u][v];sum[u][v]-=k-1;
   }
  }else ++n;
  for(int k=0;k<N;++k){
   p[k]=s.p[k];
   if(k){
    ++count[p[k-1]][p[k]];sum[p[k-1]][p[k]]+=k-1;
   }
  }
  // Moments are accumulated once per observation, outside the move loop.
  int a[505]={},b[505]={};
  for(int t=0;t<n;++t)for(int j=0;j<N;++j){int z=logp[t][j];a[z]+=j;b[z]+=j*j;}
  double f=1./n;
  for(int j=0;j<N;++j){
   double z=mean[j]=f*a[j];var[j]=max(0.,f*b[j]-z*z);
  }
 }
 int predict(int u,int v,int i,int j,int du,int dv,double cost,bool baseline)const{
  if(n<2||abs(i-j)<=1)return baseline;
  double du0=mean[u]-i,dv0=mean[v]-j;
  double pu=1.+sqrt(var[u]+du0*du0),pv=1.+sqrt(var[v]+dv0*dv0);
  double bias=.064*(baseline?1.:-1.)+.158*clamp(.2*(du-dv),-3.,3.)+.084*clamp(cost*3,-3.,3.);
  double drift=.18*(pv-pu)/(pv+pu)+.124*(i+1>j?1.:-1.)*(du0/pu+dv0/pv);
  double prior=0.;
  if(int z=count[u][v])prior=clamp((2.*sum[u][v]/z+1.-i-j)/(i+1-j),-1.,1.);
  return bias+atof(envs("SHIFTW","1"))*drift+atof(envs("PRIORW","1"))*.51*prior>=0;
 }
} placement;
