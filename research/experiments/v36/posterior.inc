// Track both occupancy (duration) and arrivals (a new observation after
// an absence) on the entire path. No extra samples enter the archive DP.
struct Posterior{
 static constexpr int dim=28;
 using Feature=array<float,dim>;
 int seen=0;
 int live[505][505]={},enter[505][505]={},latest[505][505]={};
 int bin[505][505]={},row[505][506]={};
 int initial[505][505]={};
 double logn[8192],loge[8192],age[8192],unit;
 void push(const State&s){
  if(seen>=8191)return;
  ++seen;
  for(int i=0;i<N;i++){
   int u=s.p[i];bin[u][i]++;
   if(i+1==N)continue;
   int v=s.p[i+1];enter[u][v]+=(latest[u][v]+1!=seen||seen==1);latest[u][v]=seen;live[u][v]++;
  }
 }
 void init(const State&s){
  unit=.001+38*min(.01,s.invQG);
  for(int i=0;i<=seen;i++){
   logn[i]=log1p(200.*i/seen);
   loge[i]=log1p(260.*i/seen);
   age[i]=i?log(1.+16.*(seen-i)/seen):3.5;
  }
  for(int u=0;u<N;u++){
   row[u][0]=0;for(int i=0;i<N;i++)row[u][i+1]=row[u][i]+bin[u][i];
  }
 }
 int present(int u,int i,int d)const{return row[u][min(N,i+d+1)]-row[u][max(0,i-d)];}
 Feature feature(const State&s,int u,int v)const{
  int i=s.pos[u]+1,j=s.pos[v],x=i==N?N:s.p[i],y=j?s.p[j-1]:N;
  double inv=1./unit;
  auto reduced=[&](int a,int b){return a==N||b==N?0.:(sv(a,b)*s.invQG-.002*rv(a,b)-res[a]-bid[b])*inv;};
  double z=(sv(u,v)*s.invQG-.002*rv(u,v))*inv,reg=reduced(u,v),fee=tax[u][v]*inv;
  double lu=clamp(double(WindowPenalty::distance(u,j-1+(i>j)))*.16,0.,1.);
  double lv=clamp(double(WindowPenalty::distance(v,i-(i>j)))*.16,0.,1.);
  double cu=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*INV_B*inv;
  double cv=((s.PO[i]-s.PO[j])*PIN[v]-(s.PP[i]-s.PP[j])*O[v])*INV_B*inv;
  cu=clamp(cu,-1.,3.);cv=clamp(cv,-1.,3.);
  double fv=logn[present(v,i,3)],fu=logn[present(u,j-1,3)];
  int h=live[u][v],d=enter[u][v];
  double features[]={
   z,reg,max(0.,reg),min(fee,1.),
   logn[h],loge[d],age[latest[u][v]],double(h==0),
   max(fu,fv),min(fu,fv),fu-fv,logn[present(u,j-1,12)]+logn[present(v,i,12)],
   cu,cv,min(cu,cv),min(cu+lu,cv+lv),lu,lv,
   double(abs(i-j))/N,min(1.,.02*abs(i-j)),double(abs(i-j)<=6),double(i>j),
   reduced(y,v),reduced(u,x),x==N?0.:logn[live[u][x]],y==N?0.:logn[live[y][v]],
   double(initial[u][v]&1),double(initial[u][v]&2)*.5
  };
  Feature f;static_assert(sizeof(features)==dim*sizeof(double));copy_n(features,dim,f.begin());return f;
 }
 void base(){
  for(int i=0;i<N;i++){
   for(int j:preferred[i])initial[i][j]|=1;
   for(int j=0;j<nr[i];j++)initial[invQ[i][j]][i]|=2;
  }
 }
};
static Posterior book0;
