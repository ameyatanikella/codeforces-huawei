// Frequent visits to a legal boundary give information beyond violation count.
// All effects are decided at observation times outside the rotation search.
struct Boundary{
 static constexpr int M=16;
 int cycle=0,slot=0;
 int16_t count[505]={},touch[505]={},old[505]={};
 unsigned char visits[16][505]={},at[16][505]={};
 double level[505]={};
 int total=0,hit=0,focus=0,cost=0,instances=0,batches=0;
 int mode=atoi(envs("CHANNEL","1")),begin=atoi(envs("START","24"));
 double price=atof(envs("WALL","4.8")),push=atof(envs("AIM","0.43"));
 double from=0;
 void scan(const State&s,const WindowPenalty&w,double t){
  slot=cycle++&(M-1);from=t;
  if(t<begin*.01)return;
  ++batches;
  for(int k=0;k<N;++k){
   int j=s.p[k],d=min(k-lo[j],hi[j]-k);
   count[j]+=(d<0)-visits[slot][j];
   touch[j]+=(d==0)-at[slot][j];
   visits[slot][j]=d<0;at[slot][j]=d==0;
   double x=count[j],y=touch[j];
   // Shrink short histories toward zero, saturate for frequent breaches.
   if(mode==2)y=2;
   if(mode==3)x=d<0?4.:0.,y=2;
   if(mode==4)x=0;
   double a=(x*(.22+.13*min(6.,y))+.030*y);
   level[j]=a/(a+2.);
   total+=(d<0);hit+=(d==0);focus+=level[j]>.5;cost+=w.multiplier[j]-4;instances++;
  }
 }
 void weigh(WindowPenalty&w,const State&s){
  if(!price||from<begin*.01)return;
  for(int k=0;k<N;++k){
   int j=s.p[k];
   old[j]=min<int>(20,max<int>(4,(old[j]?old[j]:4)+(w.D[k]?2:-1)));
   int z=int(round(price*level[j]));
   w.multiplier[j]=clamp(old[j]+z,4,24);
  }
  w.init(s);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];
 }
 double priority(int a,int b)const{
  return push*(max(level[a],level[b])+.27*min(level[a],level[b]));
 }
} boundary;
