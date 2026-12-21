// Lower-bound the cost of accepting each position in a feasible order.
// Sum one half of all charges incident on this agent, forcing all window
// and precedence implications of putting that agent in that slot.
struct Dual44 {
 static constexpr double inf=1e6;
 double pos[505][505],link[505][505],a[505],b[505],mu[505],nu[505];
 int mate[505],bypos[505];
 double fixed=0,assign=0,unc=0,ac=0,unc2=0;
 double hung(int n,double c[][505],double*r,double*s,int*match){
  int p[506]={},prev[505];
  fill_n(r,n,0.);fill_n(s,n,0.);
  for(int i=0;i<n;i++){
   double best[505];bool done[506]={};
   fill_n(best,n,1e10);int j=n;p[n]=i+1;
   do{
    done[j]=1;int u=p[j]-1;
    double x=1e10;int q=-1;
    for(int t=0;t<n;++t)if(!done[t]){
     double f=c[u][t]-r[u]-s[t];
     if(best[t]>f)best[t]=f,prev[t]=j;
     if(best[t]<x)x=best[t],q=t;
    }
    for(int t=0;t<n;t++)
     if(done[t])r[p[t]-1]+=x,s[t]-=x;
     else best[t]-=x;
    r[i]+=x;j=q;
   }while(p[j]);
   while(j!=n){int w=prev[j];p[j]=p[w];j=w;}
  }
  double q=0;
  for(int j=0;j<n;j++)match[p[j]-1]=j,q+=c[p[j]-1][j];
  return q;
 }
 void positions(){
  fixed=0;
  for(int u=0;u<N;u++){
   fixed+=INV_B*(PIN[u]*L0+POUT[u]*O[u]);
   ll raw=0;
   vector<pair<ll,int>> candidates;
   int forced=0;
   for(int v=0;v<N;v++)if(u!=v){
    ll d=O[v]*PIN[u]-O[u]*PIN[v];
    raw+=O[u]*PIN[v];
    if(isAnc(u,v)||hi[v]<lo[u])raw+=d,++forced;
    else if(!isAnc(v,u)&&lo[v]<hi[u])candidates.emplace_back(d,v);
   }
   sort(candidates.begin(),candidates.end());
   int nr=int(candidates.size());int start[505],finish[505],nx[505],ne[505];
   fill_n(start,N,-1);fill_n(finish,N,-1);
   int bit[506]={};ll val[506]={};
   auto change=[&](int i,int d){
    ll term=candidates[i].first*d;
    for(int k=i+1;k<=nr;k+=k&-k)bit[k]+=d,val[k]+=term;
   };
   for(int i=0;i<nr;i++){
    int v=candidates[i].second;
    if(lo[v]+1<N)nx[i]=start[lo[v]+1],start[lo[v]+1]=i;
    ne[i]=finish[hi[v]],finish[hi[v]]=i;
   }
   int free=0;
   fill_n(pos[u],N,inf);
   for(int k=0;k<=hi[u];k++){
    for(int i=start[k];i>=0;i=nx[i])if(hi[candidates[i].second]>=k)change(i,1),++free;
    for(int i=finish[k];i>=0;i=ne[i]){
     int v=candidates[i].second;
     if(lo[v]<k)change(i,-1),--free;
     if(lo[v]==k&&k>=lo[u])pos[u][k]=-inf;
     raw+=candidates[i].first;++forced;
    }
    if(k<lo[u])continue;
    if(pos[u][k]<0){pos[u][k]=inf;continue;}
    int need=k-forced;if(need<0||need>free)continue;
    ll sum=raw;int idx=0;
    for(int add=256;add>0;add>>=1)if(idx+add<=nr&&bit[idx+add]<=need){
     idx+=add;need-=bit[idx];sum+=val[idx];
    }
    pos[u][k]=.5*sum*INV_B;
   }
  }
  assign=hung(N,pos,a,b,bypos)+fixed;
  for(int u=0;u<N;u++)for(int k=0;k<N;k++)pos[u][k]=max(0.,pos[u][k]-a[u]-b[k]);
 }
 double arcs(double qq,double f){
  fill_n(link[N],N+1,inf);
  for(int u=0;u<N;u++){
   fill_n(link[u],N+1,inf);
   if(!lo[u])link[N][u]=f*pos[u][0];
   if(hi[u]==N-1)link[u][N]=f*pos[u][N-1];
   for(int v=0;v<N;v++)if(canBeAdj(u,v)){
    double d=0;
    if(f>0){
     int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
     double h=inf;
     for(int k=l;k<=r;k++)h=min(h,pos[u][k]+pos[v][k+1]);
     d=f*h;
    }
    link[u][v]=d-qq*sv(u,v)+.002*rv(u,v);
   }
  }
  return hung(N+1,link,mu,nu,mate);
 }
};
