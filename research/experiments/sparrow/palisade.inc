// Ephemeral constraints on small sets of pairs. Add only forward arcs
// satisfied by the current route. Restore every original adjacency list
// before changing orientation, recombining, repairing or leaving the walk.
struct Palisade{
 CONF
 RNG r{811193};
 int n=0,left[505],right[505];
 DIAG
 void release(const State&s,bool bypass=false){
  while(n){
   int a=left[--n],b=right[n];
   VALID
   succ[a].pop_back();pred[b].pop_back();
  }
  RESTORED
 }
 void choose(const State&s,double f){
  if(!mode||f<(mode&8?.12:.33)||f>(mode&16?.68:.92)||BEST.p.empty())return;
  if(mode&32){int edges=0;for(auto &row:succ)edges+=int(row.size());if(edges>2*N)return;}
  int used[505]={};
  int step=mode&2?2:mode&4?8:4;
  int radius=mode&64?max(N/2,8):mode&128?20:64;
  int votes=mode&256?4:0;
  int ref[4][505];
  for(int j=0;j<votes;j++){
   if(net.n<10)return;
   auto &q=net.p[net.n-1-j*min(net.n/4,80)];
   for(int k=0;k<N;k++)ref[j][q[k]]=k;
  }
  BEFORE
  for(int i=r.range(step);i<N;i+=step){
   int a=s.p[i];if(used[a])continue;
   int b=-1;double best=-1.e30;
   for(int k=0;k<5;k++){
    int d=2+r.range(radius);
    if(i+d>=N)continue;
    int u=s.p[i+d];if(used[u])continue;
    if(isAnc(a,u)||isAnc(u,a))continue;
    if(!(mode&512)&&BEST.pos[a]>=BEST.pos[u])continue;
    int agree=0;
    for(int j=0;j<votes;j++)agree+=ref[j][a]<ref[j][u];
    if(agree<votes)continue;
    double win=(O[u]*PIN[a]-O[a]*PIN[u])*INV_B;
    if(!(mode&1024)&&win<=0.)continue;
    double key=win*(mode&2048?-1:1)/scal;
    if(mode&4096)key-=.006*d;
    if(key>best)b=u,best=key;
   }
   if(b<0)continue;
   left[n]=a;right[n++]=b;used[a]=used[b]=1;
   succ[a].push_back(b);pred[b].push_back(a);
   BOUND
  }
  COUNT
 }
} palisade;
