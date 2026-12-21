// Messages indexed by agent and position. For each location estimate
// the cost of attaching a prefix or suffix of good-priced neighbors.
// Evaluate an arc by minimizing their combined displacement at one
// common location. The approximation only guides search decisions.
struct LocationField{
 static constexpr int W=32;
 using Table=float[505][W];
 alignas(32) Table place,left,right,front,back;
 alignas(32) float harm[505][505]{};
 int mode=0,rounds=2;
 double factor=0,pay=0,next=.15;
 void init(int m){
  mode=m;rounds=m&1?0:m&2?4:2;
  factor=m&4?.22:m&8?.91:.5;
  pay=m&16?.16:m&32?0.:.057;
  next=m&64?.38:.14;
 }
 void fit(const State&s,double frac){
  next=frac+(mode&128?.225:.127);
  double unit=.001+38*min(.01,s.invQG);
  double q=INV_B/unit,limit=mode&256?.38:1.33;
  double gap=mode&512?.0:.24;
  for(int u=0;u<N;u++){
   int l=lo[u],h=hi[u],a=l,b=h;
   for(int v:pred[u])a=max(a,s.pos[v]+1);
   for(int v:succ[u])b=min(b,s.pos[v]-1);
   double best=1e100,x[W];
   for(int t=0;t<W;t++){
    int i=t*N/W,j=(t+1)*N/W-1;
    int k=clamp((i+j+1)/2,max(i,min(j,a)),min(j,max(max(i,min(j,a)),b)));
    if(s.pos[u]>=i&&s.pos[u]<=j)k=s.pos[u];
    double bill=(PIN[u]*s.PO[k]-O[u]*s.PP[k])*q;
    double w=gap*min(7,max(0,max(a-j,i-b)))+.23*min(15,max(0,max(l-j,i-h)));
    x[t]=bill+w+.085*abs(s.pos[u]-k)/N;
    best=min(best,x[t]);
   }
   for(int t=0;t<W;t++)place[u][t]=left[u][t]=right[u][t]=min(limit,.62*(x[t]-best));
  }
  for(int pass=0;pass<rounds;pass++){
   for(int u=0;u<N;u++)for(int t=0;t<W;t++)
    front[u][t]=back[u][t]=.53f;
   for(int u=0;u<N;u++)for(int v=0;v<N;v++){
    if(weight[u][v]<-10)continue;
    float regret=(res[u]+bid[v]-.001*(junction[u][v]&524287)*s.invQG+.000002*(junction[u][v]>>19))/unit;
    if(regret>.53f)continue;
    for(int t=0;t<W;t++){
     front[v][t]=min(front[v][t],regret+left[u][t]);
     back[u][t]=min(back[u][t],regret+right[v][t]);
    }
   }
   for(int u=0;u<N;u++)for(int d=0;d<2;d++){
    float*y=d?left[u]:right[u],*z=d?front[u]:back[u];
    float low=10.;
    for(int t=0;t<W;t++){
     int a=d?max(0,t-1):min(W-1,t+1);
     y[t]=place[u][t]+.72f*min(z[t],z[a]+.056f);low=min(low,y[t]);
    }
    for(int t=0;t<W;t++)y[t]-=low;
   }
  }
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(weight[u][v]<-10){harm[u][v]=0;continue;}
   float cost[8]={2,2,2,2,2,2,2,2};
   for(int t=0;t<W;t+=8)for(int j=0;j<8;j++)
    cost[j]=min(cost[j],left[u][t+j]+right[v][t+j]);
   float fee=*min_element(cost,cost+8);
   harm[u][v]=min(.8f,fee)*unit;
  }
 }
 void guide(const State&s){
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-10.)
   weight[u][v]=sv(u,v)*s.invQG-.002*rv(u,v)-.04*tax[u][v]-factor*harm[u][v];
 }
 void shade(double frac){
  double slope=pay*clamp((.94-frac)*6.,0.,1.);
  if(!slope)return;
  if(mode&1024)slope=-slope;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   float penalty=harm[u][v]*slope;
   relief.rebate[u][v]-=penalty;
   //FVS
  }
 }
} location;
