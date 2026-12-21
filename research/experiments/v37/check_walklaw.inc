int main(){
 T_START=chrono::steady_clock::now();
 long long paths=0,states=0,steps=0,tests=0;
 auto &w=walks;
 for(int r=0;r<120;r++){
  int n=r<2?7:2+randomBits.range(5);State a=generateCase(n,r,false);
  w.rounds=1;w.degree=2+randomBits.range(4);w.prepare(1./QG_EST);
  for(int i=0;i<n;i++)w.rare[i]=.5+randomBits.uni();
  double logZ=w.pass(true);
  double m[8][8]={},p[8][8]={},Z=0,kernel[8][8]={};
  for(int u=0;u<n;u++)for(int j=0;j<w.size[u];j++)kernel[u][w.edge[u][j]]=w.w[u][j];
  int order[8];
  auto enumerate=[&](auto&&rec,int k,double f)->void{
   if(k==n){
    ++paths;Z+=f;
    for(int t=0;t<n;t++){
     int x=order[t];m[t][x]+=f;
     if(t){
      int i=order[t-1];double z=kernel[i][x];p[i][x]+=f*z/(w.base+z);
     }
    }
    return;
   }
   for(int i=0;i<n;i++)if(w.node[k][i]){
    order[k]=i;double b=k?w.base+kernel[order[k-1]][i]:1.;
    rec(rec,k+1,f*w.node[k][i]*w.rare[i]*b);
   }
  };
  enumerate(enumerate,0,1.);
  assert(abs(logZ-log(Z))<1.e-7);
  for(int i=0;i<n;i++){
   double q=0;
   for(int t=0;t<n;t++){
    assert(abs(w.marg[t][i]-m[t][i]/Z)<1.e-7);q+=m[t][i]/Z;
    states++;
   }
   assert(abs(q-w.occ[i])<1.e-7);
   for(int j=0;j<w.size[i];j++)assert(abs(w.sum[i][j]-p[i][w.edge[i][j]]/Z)<1.e-7),steps++;
  }
  tests++;
 }
 for(int r=0;r<20;r++){
  w.degree=40;w.rounds=r%4+2;
  int n=r==0?500:51+randomBits.range(80);
  State a=generateCase(n,r,false);
  double all=0;
  for(int i=0;i<n;i++){
   all+=w.occ[i];
   for(int k=0;k<n;k++)assert(isfinite(w.extra[i][k])&&isfinite(w.position[i][k]));
  }
  assert(abs(all-n)<1.e-6);
 }
 printf("Verified %lld distributions with %lld paths, %lld site marginals, %lld link marginals and 20 larger instances.\n",tests,paths,states,steps);
}
