// Track the age of a local return, even when moves elsewhere have
// changed the full-route hash. Work in the original edge orientation.
struct Returns{
 int last[505][505],tag[505][505];
 int index[505],tail[48],was[48],target[48],size=0;
 int phase=0,mode=0,tenure=24;
 double strength=1.,temp=0.,from=.24,to=.94;
 bool active=false;
 struct Bin{long long calls,added,kept,veto,live;};
 Bin counts[1024];
 long long skipped=0;
 inline void add(int u,int v){
  if(u<0)u=N;
  if(index[u])return;
  index[u]=++size;tail[size]=u;was[size]=v<0?N:v;target[size]=-1;
 }
 void sample(const State&s){
  if(!(mode&64))return;
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];if(mirrored)swap(a,b);
   counts[tag[a][b]].live++;
  }
 }
 // Called only once all feasibility tests have passed.
 inline bool block(const State&s,const Move&m,int depth,double surplus,double coin){
  if(m.type)return false;
  int x[3]={s.at(m.a-1),s.p[m.b-1],s.p[m.c]},y[3]={s.p[m.a],s.p[m.b],s.at(m.c+1)};
  size=0;
  for(int k=prevDepth;k>=depth;k--)for(int j=0;j<3;j++)
   add(tails[k][j],heads[k][(j+1)%3]);
  for(int j=0;j<3;j++){
   int u=x[j]<0?N:x[j],b=y[(j+1)%3];
   add(u,y[j]);target[index[u]]=b<0?N:b;
  }
  int t=tide.at+1,limit=0,changed=0,old=0,recent=0,lastTouch=0;
  bool back=depth<=prevDepth;
  for(int j=1;j<=size;j++){
   int u=tail[j];index[u]=0;
   if(target[j]<0){
    int v=u==N?s.p[0]:s.at(s.pos[u]+1);target[j]=v<0?N:v;
   }
   int v=target[j];if(was[j]==v)continue;
   if(mirrored)swap(u,v);
   int dt=t-last[u][v];
   ++changed;old+=dt<=tenure;recent+=dt<=4;
   limit=max(limit,dt);
   lastTouch=max(lastTouch,last[u][v]);
  }
  int group=limit<=2?0:limit<=4?1:limit<=8?2:limit<=16?3:limit<=32?4:limit<=64?5:limit<=128?6:limit<=256?7:limit<=1024?8:9;
  int bucket=1+(phase*2+back)*10+group;
  auto &b=counts[bucket];
  if(mode&64)b.calls++,b.added+=changed;
  if(active&&changed&&(mode&1)&&(!(mode&8)||!back)){
   bool returning=mode&2?old*3>=changed*2:limit<=tenure;
   if(mode&16)returning|=recent>=2;
   if(returning){
    double scale=1.;
    if(mode&32)scale=double(tenure+1-min(limit,tenure))/(tenure+1);
    if(!(mode&4)||surplus<temp*strength*scale){
     ++b.veto;++skipped;return true;
    }
   }
  }
  for(int j=1;j<=size;j++){
   int u=tail[j],v=was[j],z=target[j];if(v==z)continue;
   if(mirrored){
    last[v][u]=t;
    if(mode&64)tag[z][u]=bucket;
   }else{
    last[u][v]=t;
    if(mode&64)tag[u][z]=bucket;
   }
  }
  return false;
 }
 void end(const State&s){
  if(mode&64){
   for(int i=1;i<N;i++){
    int a=s.p[i-1],b=s.p[i];if(mirrored)swap(a,b);
    counts[tag[a][b]].kept++;
   }
   for(int i=0;i<1024;i++){
    auto&b=counts[i];
    if(b.calls||b.kept)fprintf(stderr,"b %d %lld %lld %lld %lld %lld\n",i,b.calls,b.added,b.kept,b.veto,b.live);
   }
  }
  fprintf(stderr,"returns %lld\n",skipped);
 }
} returns;
