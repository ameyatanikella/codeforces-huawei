// Weight a recurring link by the number of times it came back after being
// removed. Its uninterrupted lifetime alone is weak evidence. No learned
// term participates in the incumbent score.
struct Reentry{
 int mode=0,episodes=0,n=0,proposed=0;
 float signal[505][505]={};
 int alt[505][4],width[505]={};
 double spent=0;
 void build(const State&s,const Trellis&bank,double frac,double scale,float rebate[][505]){
  if(!mode||!bank.n)return;
  ++episodes;
  double ts=elapsed();
  static short arrivals[505][505],total[505][505];
  int last[505];
  fill_n(last,N,-1);
  int low=(mode&1)?max(0,bank.n-720):0;
  int end=bank.n;
  if(mode&2)end=min(end,1340);
  if(mode&4)end=max(low,end-min(280,(end-low)/3));
  memset(total,0,sizeof(total));memset(arrivals,0,sizeof(arrivals));
  for(int t=low;t<end;t+=(mode&8)?6:1){
   auto*row=bank.p[t];
   for(int i=1;i<N;i++){
    int a=row[i-1],b=row[i];
    ++total[a][b];
    if(last[a]!=b)++arrivals[a][b],last[a]=b;
   }
   last[row[N-1]]=-1;
  }
  n=end-low;
  double z=clamp(((mode&16?.91:.75)-frac)*7.,0.,1.);
  double value=z*scale*(mode&32?.092:mode&64?.019:.046)*(mode&128?-1.:1.);
  double cap=(mode&8)?6.:1.;
  for(int i=0;i<N;i++){
   int k=0;
   for(int j=0;j<N;j++){
    int t=arrivals[i][j];signal[i][j]=0;
    if(!t)continue;
    double survival=min(1.,cap*total[i][j]/max(1,n));
    double seen=(t-1)/(t+3.);
    double merit=mode&256?survival:mode&512?seen:mode&1024?sqrt(survival*seen):.69*seen+.31*survival;
    signal[i][j]=merit;
    if(!(mode&2048))rebate[i][j]+=float(value*merit);
    if(t<2||s.at(s.pos[i]+1)==j)continue;
    int a=k;
    while(a&&signal[i][alt[i][a-1]]<merit){
     if(a<4)alt[i][a]=alt[i][a-1];
     --a;
    }
    if(a<4)alt[i][a]=j,k=min(4,k+1);
   }
   width[i]=k;
  }
  spent+=elapsed()-ts;
 }
 bool restore(int u,int&v,uint64_t coin){
  int k=width[u];
  if(!(mode&6144)||!k||((coin>>53)&7)>(mode&8192?4:1))return false;
  v=alt[u][((coin>>24)&255)*k>>8];++proposed;
  return true;
 }
} priorTours;
