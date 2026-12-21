// Conditional empirical proposal: when a sampled order has u followed
// by x, what tends to come after u in the next different observation?
// Record only the new job and an estimate of which end moved and by how
// many places. All delta, penalty, precedence and budget checks are fresh.
struct Gateway{
 int period=atoi(envs("PERIOD","8192")),sub=atoi(envs("READ","5")),detail=atoi(envs("DETAIL","3")),policy=atoi(envs("COND","3"));
 int density=atoi(envs("DENS","8")),hold=atoi(envs("SUPPORT","0"));
 double early=atof(envs("EARLY",".12")),close=atof(envs("UNTIL",".96"));
 int epoch=0,previous[505],old[505],pos[505],from[505];ll events=0,served=0,tries=0;
 struct Row{uint16_t item[8]={};uint16_t n=0,last=0;};
 Row bank[505][505];
 void insert(int u,int x,int v,bool side,int gap){
  if(v<0||v==u)return;
  int code=v+(int(side)<<9)+(min(63,max(1,gap))<<10);
  auto &r=bank[u][x<0?N:x];
  int j=r.n&7;
  if(policy&4)for(int k=0;k<min(8,int(r.n));k++)if((r.item[k]&511)==v){r.item[k]=code;r.last=epoch;return;}
  r.item[j]=code;r.n++;r.last=epoch;events++;
 }
 void update(const State&s,double part){
  if(part<early||part>close)return;
  if(epoch){
   for(int k=0;k<N;k++){
    int u=s.p[k],v=s.at(k+1),x=previous[u];if(v==x)continue;
    auto note=[&](int dest,int initial,int i,int j,int b,bool direct){
     if(dest<0)return;
     bool side=abs(i-b)<=abs(j-b);int gap=1;
     if(i>j)gap=side?i-b:b-j;
     else{
      int a=side?j:i-1,d=side?b:b-1;
      int step=side?1:-1;
      for(int t=1;t<20;t++){
       int h=a+t*step,k=d+t*step;if(h<0||h>=N||k<0||k>=N)break;
       if(direct?old[h]!=s.p[k]:s.p[h]!=old[k])break;
       ++gap;
      }
     }
     insert(u,initial,dest,side,gap);
    };
    if(policy&1)note(v,x,pos[u]+1,v<0?N:pos[v],k+1,true);
    if(policy&2)note(x,v,k+1,x<0?N:s.pos[x],pos[u]+1,false);
   }
  }
  ++epoch;
  for(int k=0;k<N;k++){
   int u=old[k]=s.p[k];previous[u]=s.at(k+1);pos[u]=k;
  }
 }
 int seek(const State&s,int u,uint64_t z){
  if(!epoch||int(z>>34&15)>=density)return 0;
  tries++;
  int k=s.pos[u]+1;
  const Row&t=bank[u][k==N?N:s.p[k]];
  if(!t.n||t.n<hold)return 0;
  int d=t.n<8?t.n:8;
  int sel=((z>>53)*d)>>11;
  served++;
  return t.item[sel];
 }
} gateway;
