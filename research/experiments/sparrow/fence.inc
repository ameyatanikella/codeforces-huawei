// Temporary partial-order restrictions on proposed rotations. A separate
// structure keeps the input DAG and final feasibility test untouched.
// Inspired by the search-space manipulation approach to SOP,
// https://doi.org/10.1016/j.cor.2007.05.003
struct Fence{
 int mode=0,epoch=0;
 double from=.31,until=.925,step=.04,next=0;
 bool active=false;
 int before[505],after[505],pos[12][505],calls=0,arcs=0;
 ll checked=0,stopped=0;
 void init(){
  mode=atoi(envs("MODE","0"));from=mode&1?.145:mode&2?.57:.33;
  until=mode&4?.65:mode&8?.975:.90;
  step=mode&16?.014:mode&32?.116:.047;
  active=false;next=from;
 }
 void update(const State&s,double f,int16_t(*history)[505],int n){
  if(mode&1048576)return;
  if(f>=until){active=false;return;}
  if(f<next||n<8)return;
  next=f+step;active=true;
  int count=mode&64?11:mode&128?3:7;
  int span=min(n-1,mode&256?1150:mode&512?60:390);
  for(int i=0;i<count;i++){
   auto row=history[n-1-(span*i)/(count-1)];
   for(int j=0;j<N;j++)pos[i][row[j]]=j;
  }
  ll all=0;
  int target=mode&1024?4:mode&2048?30:12;
  int scope=mode&4096?N:mode&8192?max(10,N/8):max(25,N/3);
  for(int j=0;j<N;j++){
   int u=s.p[j];before[u]=after[u]=-1;
   if((mode&16384)&&N>3&&((j+epoch)&1))continue;
   for(int sign:{-1,1}){
    double high=-1.e30;
    int win=-1;
    for(int k=target;k<=scope;k+=1+k/19){
     int t=j+sign*k;if(t<0||t>=N)break;
     int v=s.p[t];
     if(sign<0?isAnc(u,v):isAnc(v,u))continue;
     long long order=sign*(O[v]*PIN[u]-O[u]*PIN[v]);
     if(order<=0&&!(mode&32768))continue;
     int low=k;
     for(int q=0;q<count;q++)low=min(low,sign*(pos[q][v]-pos[q][u]));
     if(low<(mode&65536?target:1))continue;
     double key=(mode&131072?0.:double(order)*INV_B*3600.)-.012*k+.006*low;
     if(key>high)high=key,win=v;
     if(mode&262144)break;
    }
    (sign<0?before[u]:after[u])=win;
    all+=win>=0;
   }
  }
  arcs+=all;calls++;epoch++;
 }
 bool allowed(const State&s,const Move&m){
  if(!active)return true;
  int a=m.a,b=m.b,c=m.c+1;
  checked++;
  bool left=b-a<c-b;
  int start=left?a:b,stop=left?b:c;
  for(int j=start;j<stop;j++){
   int x=s.p[j],v=left?after[x]:before[x];
   if(v<0)continue;
   int k=s.pos[v];
   if(left?(k>=b&&k<c):(a<=k&&k<b)){stopped++;return false;}
  }
  return true;
 }
 void show(){fprintf(stderr,"fence %d %d %lld %lld\n",calls,arcs,checked,stopped);}
} fence;
