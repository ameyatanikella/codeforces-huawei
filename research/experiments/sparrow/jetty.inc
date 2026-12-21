// Draw complete directed pairs according to the estimated assignment.
// Allocate additional draws to endpoints where the current transition
// is implausible. Build a finite table once, then choose in constant time.
struct Jetty{
 int mode=0,rate=0,present=0,epoch=0,group=0;
 int edge[505][32],mixed[1024];
 ll quickDraw=0,fanDraw=0,same=0,hits=0,reject=0;
 bool chosen=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  rate=mode&1?2:mode&2?10:mode&4?16:5;
  group=mode&8?0:mode&16?16:mode&32?10:5;
 }
 void refresh(const State&s){
  ++epoch;present=0;
  double p[505],mu[505],weight[505],full=0;
  for(int u=0;u<N;u++){
   double n=0.;
   for(int k=0;k<Basin::K;k++)n+=(k+.5)*basin.prob[u][k];
   mu[u]=n*N/Basin::K;
  }
  auto sample=[&](int *tab,int m,double *w,int n,double total){
   double c=w[0];int j=0;
   for(int h=0;h<m;h++){
    double threshold=(h+.5)*total/m;
    while(j+1<n&&c<threshold)c+=w[++j];
    tab[h]=j;
   }
  };
  for(int u=0;u<N;u++){
   int i=s.pos[u],now=s.at(i+1);
   double total=0,maxp=0,best=0;
   auto row=basin.probEdge[u];double seen=now<0?.0:row[now];
   for(int v=0;v<N;v++){
    p[v]=0;
    if(row[v]<=0.||(!(mode&64)&&v==now))continue;
    if(mode&128)p[v]=sqrt(row[v]);
    else if(mode&256)p[v]=row[v];
    else if(mode&512)p[v]=row[v]*row[v];
    else p[v]=row[v]*sqrt(row[v]);
    total+=p[v];maxp=max(maxp,p[v]);best=max(best,double(row[v]));
   }
   auto tab=edge[u];
   if(total>1.e-12){
    sample(tab,32,p,N,total);
    for(int h=0;h<32;h++){
     int v=tab[h],j=s.pos[v];
     double meeting=0.,mass=0;
     for(int k=0;k<Basin::K;k++){
      double w=basin.a[u][k]*basin.b[v][k];
      meeting+=w*(k+.5);mass+=w;
     }
     double aim=(mode&1024)?.5*(mu[u]+mu[v]):meeting*N/Basin::K/max(1.e-12,mass);
     bool side=abs(i+.5-aim)<abs(j+.5-aim);
     if(mode&2048)side=!side;
     if(mode&4096)side=bool(h&1);
     tab[h]|=(side?2:1)<<16;
    }
    weight[u]=max(.01,best)/(best+seen+.1);
    if(mode&8192)weight[u]=max(.02,best);
    if(mode&16384)weight[u]=max(.0,1.-seen);
    if(mode&32768)weight[u]=max(.001,maxp/total);
    if(mode&65536)weight[u]*=weight[u];
    full+=weight[u];
   }else{
    fill_n(tab,32,-1);weight[u]=0.;
   }
  }
  if(full>1.e-8)sample(mixed,1024,weight,N,full),present=1;
 }
 bool draw(const State&s,int&u,int&pair,uint64_t r,bool fan){
  chosen=false;
  if((fan&&(mode&131072))||(!fan&&(mode&262144)))return false;
  if(!present||basin.reverse!=mirrored)return false;
  unsigned z=(r^(r>>24))*0x27d4eb2dU;
  if(int(z>>28)>=rate)return false;
  int i=int((z>>23)&15)<group?mixed[(z>>8)&1023]:u;
  int e=edge[i][z&31];
  if(e<0)return false;
  if(s.at(s.pos[i]+1)==(e&65535)){
   ++same;e=edge[i][(z>>18)&31];if(e<0||(e&65535)==s.at(s.pos[i]+1))return false;
  }
  u=i;pair=e;chosen=true;
  if(fan)++fanDraw;else ++quickDraw;
  return true;
 }
 void show(long it,long ac){
  fprintf(stderr,"jetty %ld %ld %d %lld %lld %lld %lld %.5f\n",it,ac,epoch,quickDraw,fanDraw,same,hits,basin.spent);
 }
} jetty;
