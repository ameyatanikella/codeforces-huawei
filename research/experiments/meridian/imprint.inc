// Short path-relinking phases. Choose a high-scoring past trajectory,
// give a temporary price to the joins it uses and optionally discourage
// the conflicting current ones. Clear the added prices at the end of the
// phase. The incumbent always uses original costs and a legal permutation.
struct Guide{
 int mode=0,period=16384,choice[505],ref[505],bound[505],region=0;
 bool active=false;
 float pay=0,charge=0;
 RNG r{9486589127ULL};
 void init(int m){
  mode=m;
  period=mode&1?4096:mode&2?65536:16384;
 }
 void shift(int x,int y,float d){
  if(y<0||!d)return;
  relief.rebate[x][y]+=d;
  //FASTSYNC
 }
 void undo(){
  if(active)for(int i=0;i<N;i++){
   shift(i,choice[i],-pay);shift(i,ref[i],charge);
  }
  active=false;
 }
 void select(const State&s,double frac,long t,double pressure){
  if(t&(period-1))return;
  undo();
  if(net.n<128||!relief.strength||frac<(mode&4?.38:.53)||frac>.936)return;
  if(!(t&period)&&!(mode&8))return;
  // Prefer snapshots that score well under the current derivative.
  // A different snapshot in each phase avoids following a single path.
  int n0=net.n,back=mode&16?min(n0,240):min(n0,1200);
  int target=n0-1;double hh=-1e20;
  for(int k=0;k<((mode&32)?1:5);k++){
   int p=n0-1-r.range(back);
   auto a=net.p[p];
   ll cost=0,o=0;double val=0.;int same=0,dist=0;
   for(int j=0;j<N;j++){
    int u=a[j];
    if(j){
     int b=a[j-1];auto e=junction[b][u];
     val+=(e&524287)*(.001*s.invQG)-.000002*(e>>19);
     same+=(s.pos[b]+1==s.pos[u]);
    }
    cost+=o*PIN[u];o+=O[u];
    dist+=WindowPenalty::distance(u,j);
   }
   val-=INV_B*cost+dist*4*pressure+same*scal*.011;
   if(val>hh)hh=val,target=p;
  }
  auto a=net.p[target];
  for(int i=0;i<N;i++)choice[a[i]]=i+1<N?a[i+1]:-1;
  if((mode&64)&&BEST.p.size()==size_t(N))for(int i=0;i<N;i++)choice[BEST.p[i]]=BEST.at(i+1);
  double amp=mode&128?.060:mode&256?.014:.033;
  pay=(mode&512?0.:amp)*scal;
  charge=mode&1024||!pay?float(amp*scal):0.f;
  int m=mode&2048?max(25,N/5):N,start=r.range(N-m+1);
  active=true;
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);
   if(i<start||i>=start+m||v==choice[u]){
    ref[u]=choice[u]=-1;
   }else{
    ref[u]=v;
    shift(u,choice[u],pay);shift(u,v,-charge);
   }
  }
 }
} guide;
