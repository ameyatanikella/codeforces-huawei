// Fit a monotone token-to-price curve to a schedule. Pool adjacent
// groups whenever their ratios are out of order. For each job its
// insertion bill along the fitted curve is convex. Joining two jobs
// sacrifices the freedom to put them at their individual best slots.
struct Envelope{
 double charge[505][505],old[505][505],strength=.44,blend=.70;
 bool first=true;int repeat=0,updates=0;
 void refresh(const vector<int>&p){
  struct Block{ll o,w;int n;};
  Block pool[505];int h=0;
  for(int v:p){
   pool[h++]={O[v],PIN[v],1};
   while(h>1){
    auto&l=pool[h-2];auto&r=pool[h-1];
    if(l.o*r.w<=r.o*l.w)break;
    l.o+=r.o;l.w+=r.w;l.n+=r.n;--h;
   }
  }
  double a[505]={},b[505]={};int k=0;
  for(int j=0;j<h;j++){
   auto t=pool[j];double x=double(t.o)/t.n,y=double(t.w)/t.n;
   for(int i=0;i<t.n;i++,k++){a[k+1]=a[k]+x;b[k+1]=b[k]+y;}
  }
  int cheap[505];
  for(int u=0;u<N;u++){
   auto*q=charge[u];
   for(int j=lo[u];j<=hi[u];j++)q[j]=(a[j]*PIN[u]-b[j]*O[u])*INV_B;
   cheap[u]=int(min_element(q+lo[u],q+hi[u]+1)-q);
   double low=q[cheap[u]];
   for(int j=lo[u];j<=hi[u];j++)q[j]-=low;
  }
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(first)old[u][v]=tax[u][v];
   if(old[u][v]>1000)continue;
   int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
   if(l>r)continue;
   auto bill=[&](int j){return charge[u][j]+charge[v][j+1];};
   l=max(l,min(cheap[u],cheap[v]-1));r=min(r,max(cheap[u],cheap[v]-1));
   while(l<r){int m=(l+r)/2;if(bill(m+1)<bill(m))l=m+1;else r=m;}
   tax[u][v]=old[u][v]*(1.-blend)+strength*bill(l);
  }
  first=false;
 }
 void setup(){
  strength=atof(envs("POT",".7"));blend=atof(envs("MIX",".7"));
  repeat=atoi(envs("UPDATES","0"));
  auto p=scheduleBy([](int,int v){return smithRatio(v);});
  if(validOrder(p))refresh(p);
 }
} envelope;
