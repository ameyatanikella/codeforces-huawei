// Sparse weighted walks through all N slots. Missing transitions get a
// small uniform mass so that every active slot has a continuation.
// Solve only for advice. The actual order still has to be elementary.
struct WalkLaw{
 static constexpr int M=504,K=40;
 int degree=atoi(envs("PLDEG","21")),rounds=atoi(envs("PLPASS","4"));
 double heat=atof(envs("PLTEMP",".114")),bill=atof(envs("PLFEE",".34")),leak=atof(envs("PLMIN",".06"));
 double step=atof(envs("PLSTEP",".43")),blend=atof(envs("PLMIX",".66")),toll=atof(envs("PLTAX",".033"));
 double schedule=atof(envs("PLTIME",".34")),live=atof(envs("PLLIVE",".8")),line=atof(envs("PLBAND","0"));
 int edge[M][K],size[M];
 double w[M][K],sum[M][K],rare[M],node[M][M],f[M][M],marg[M][M],occ[M],base;
 float extra[M][M],position[M][M];
 // A normalized forward vector. Reuse its reciprocal partition
 // factors in reverse to accumulate exact one- and two-site marginals.
 double pass(bool final){
  double z[M],x[M],h[M],partition=0.;
  fill_n(f[0],N,1.);
  fill_n(occ,N,0.);
  for(int t=0;t<N;t++){
   auto*a=f[t];double v=0.;
   for(int i=0;i<N;i++)v+=(a[i]*=node[t][i]*rare[i]);
   partition+=log(v);z[t]=1./v;
   for(int i=0;i<N;i++)a[i]*=z[t];
   if(t==N-1)continue;
   auto*b=f[t+1];fill_n(b,N,base);
   for(int i=0;i<N;i++)if(a[i]>0)for(int j=0;j<size[i];j++)b[edge[i][j]]+=a[i]*w[i][j];
  }
  fill_n(h,N,1.);
  if(final)for(int i=0;i<N;i++)fill_n(sum[i],size[i],0.);
  for(int t=N-1;t>=0;t--){
   for(int i=0;i<N;i++){
    double q=f[t][i]*h[i];
    occ[i]+=q;if(final)marg[t][i]=q;
   }
   if(!t)break;
   double fixed=0.;
   for(int i=0;i<N;i++)fixed+=(x[i]=node[t][i]*rare[i]*h[i]*z[t]);
   fixed*=base;
   for(int i=0;i<N;i++){
    double v=fixed;
    if(f[t-1][i]>0)for(int j=0;j<size[i];j++){
     double d=x[edge[i][j]]*w[i][j];v+=d;
     if(final)sum[i][j]+=f[t-1][i]*d;
    }
    h[i]=v;
   }
  }
  return partition;
 }
 void prepare(double q){
  const double unit=.001+38*min(.01,q),temp=heat*unit;
  base=leak/N;
  auto kernel=[&](double term){return exp(clamp(term/temp,-22.,14.));};
  for(int i=0;i<N;i++){
   int len=0,p[M];rare[i]=1.;
   for(int j=0;j<N;j++){
    if(weight[i][j]>-1.e6)p[len++]=j;
    double b=j==0?bid[i]:j==N-1?res[i]:0.;
    node[j][i]=j<lowP[i]||j>highP[i]?0.:kernel(-b-bill*prof[i][j]*INV_B);
   }
   size[i]=min(len,degree);
   partial_sort(p,p+size[i],p+len,[&](int a,int b){return weight[i][a]-alpha*bid[a]>weight[i][b]-alpha*bid[b];});
   for(int j=0;j<size[i];j++){
    int a=edge[i][j]=p[j];
    w[i][j]=kernel(sv(i,a)*q-.002*rv(i,a)-toll*tax[i][a]-res[i]-bid[a]);
   }
  }
  for(int p=0;p<rounds;p++){
   pass(p==rounds-1);
   if(p+1<rounds)for(int i=0;i<N;i++)rare[i]=clamp(rare[i]*pow(max(.002,occ[i]),-step),.0001,1.e4);
  }
  for(int i=0;i<N;i++){
   for(int k=0;k<size[i];k++){
    int j=edge[i][k];
    double p=max(1.e-7,sum[i][k]/sqrt(max(.002,occ[i]*occ[j])));
    double r=weight[i][j]-res[i]-bid[j];
    extra[i][j]=float(clamp(temp*log(p)-r,-.7*unit,.3*unit));
   }
   double v=0;int delta=max(3,N/15);
   for(int k=-delta;k<N;k++){
    if(k+delta<N)v+=marg[k+delta][i];
    if(k<=-1)continue;
    if(k>delta)v-=marg[k-delta-1][i];
    position[i][k]=float(heat*log(.01+v/max(.002,occ[i])));
   }
  }
 }
} walks;
