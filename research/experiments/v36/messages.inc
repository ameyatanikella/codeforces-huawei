// A relaxed path model keeps legal local transitions but only enforces
// job multiplicities in expectation. Its backward values guide the beam.
double beta[M][M],gate[M][M],use[M][M],logz[M],shadow[M][M];
struct Menu{int cnt,to[K+2];double w[K+2];} list[M];
int passes=atoi(envs("ROUNDS","4")),stretch=atoi(envs("RADIUS","9"));
double temp=atof(envs("TEMP",".176")),step=atof(envs("DAMP",".8")),weight0=atof(envs("STRENGTH",".64"));
double token=atof(envs("BILL",".35")),soft=atof(envs("CHI",".11")),collision=atof(envs("AVOID","0"));
void prices(int m){
 double theta=1./temp;
 auto power=[&](double q){return exp(clamp(q*theta,-14.,9.));};
 for(int u=0;u<=m;u++){
  auto& row=list[u];row.cnt=0;
  beta[m][u]=power(value[u][m]);
  Mask cand=job[u].pref;
  int next=u==m?0:u+1;
  if(next<m)cand.mark(next);
  while(cand){
   int i=cand.pop();
   if(u!=m&&(job[u].pred.has(i)||job[u].early+job[u].len>job[i].late||job[u].late+job[u].len<job[i].early))continue;
   int k=row.cnt++;
   row.to[k]=i;row.w[k]=power(value[u][i]);
  }
 }
 double rent[M];fill_n(rent,m+1,1.);
 for(int k=0;k<m;k++)for(int i=0;i<m;i++){
  int t=pi[k],dis=max({0,job[i].early-t,t-job[i].late});
  double c=double((po[k]-po[i])*job[i].p-(pp[k]-pp[i])*job[i].o)*INV_B/unit;
  gate[k][i]=dis>stretch?0.:power(-soft*dis-token*clamp(c,-1.,3.));
 }
 for(int pass=0;pass<passes;pass++){
  for(int k=m-1;k>=0;k--){
   double mx=1e-140;
   for(int i=0;i<m;i++)use[k][i]=beta[k+1][i]*gate[k][i]*rent[i];
   for(int u=0;u<=m;u++){
    auto&q=list[u];double z=0;
    for(int t=0;t<q.cnt;t++)z+=q.w[t]*use[k][q.to[t]];
    beta[k][u]=z;mx=max(mx,z);
   }
   for(int u=0;u<=m;u++)beta[k][u]/=mx;
  }
  if(pass+1<passes){
   double hits[M]={},mass[M]={};mass[m]=1.;
   for(int k=0;k<m;k++){
    double next[M]={};
    for(int u=0;u<=m;u++){
     if(!mass[u]||beta[k][u]<1.e-80)continue;
     double w=mass[u]/beta[k][u];
     auto&q=list[u];
     for(int j=0;j<q.cnt;j++)next[q.to[j]]+=w*q.w[j];
    }
    double f=1.e-180;
    for(int i=0;i<m;i++)f+=(next[i]*=use[k][i]);
    for(int i=0;i<m;i++)hits[i]+=(mass[i]=next[i]/f);
    mass[m]=0;
   }
   for(int i=0;i<m;i++)rent[i]=clamp(rent[i]*pow(clamp(hits[i],.055,15.),-step),1.e-6,1.e6);
  }
 }
 for(int i=0;i<m;i++)logz[i]=temp*log(rent[i]);
 for(int k=0;k<m;k++)for(int i=0;i<m;i++){
  double h=(beta[k+1][i]+1.e-80)/(beta[k+1][k]+1.e-80);
  shadow[k][i]=clamp(temp*log(h),-1.65,1.32);
 }
}
