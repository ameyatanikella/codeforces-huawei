struct Tickets {
 static constexpr int M=1<<16;
 struct Watch{uint64_t code;uint32_t when;int freq;};
 Watch seen[3][M];
 struct Tag{int u=-1,v=-1;int bucket[4];} tag,won[8194];
 int clock=0,qtr=0,used=0,hist[505];
 ll tot[4][4][16][6]={};
 inline void origin(int u,int v,int kind){
  tag.u=u;tag.v=v;tag.bucket[3]=kind;
 }
 void count(const Tag&g,int col){
  for(int i=0;i<4;i++)tot[qtr][i][g.bucket[i]][col]++;
 }
 void earn(const State&s){
  if(tag.u<0)return;
  count(tag,2);
  if(s.at(s.pos[tag.u]+1)==tag.v){
   count(tag,3);won[used++]=tag;
  }
 }
 void start(const State&s,int it,double frac){
  if(!(it&8191)){
   for(int i=used-1;i>=0;i--){
    auto&x=won[i];if(s.at(s.pos[x.u]+1)==x.v){
     count(x,4);
     if(hist[x.u]!=x.v)count(x,5),hist[x.u]=x.v;
    }
   }
   for(int a=0;a<N;a++)hist[a]=s.at(s.pos[a]+1);
   used=0;
   qtr=min(3,int(frac*4));
  }
  tag.u=-1;clock=it;
 }
 void watch(const State&s,const Move&m){
  if(tag.u<0)return;
  uint64_t h=tag.u*512+tag.v;
  int ax=s.at(s.pos[tag.u]+1)+1,by=s.at(s.pos[tag.v]-1)+1;
  uint64_t h1=(h<<18)+ax*512+by;
  uint64_t h2=0;
  for(int i:{m.a,m.b,m.c+1}){
   h2=(h2<<18)+(s.at(i-1)+1)*512+s.at(i)+1;
  }
  uint64_t b[3]={h,h1,h2^(uint64_t(m.dC)*0x9d2c5680905ULL)};
  for(int j=0;j<3;j++){
   uint64_t k=b[j]*0x9e3779b97f4a7c15ULL;auto&r=seen[j][k>>48];
   bool same=r.freq&&r.code==k;
   unsigned gap=clock-r.when;
   int src=!same?0:gap>32768?1:gap>8192?2:gap>2048?3:gap>512?4:gap>128?5:6;
   tag.bucket[j]=src;
   r={k,(uint32_t)clock,same?r.freq+1:1};
  }
  count(tag,0);
 }
 void done(){
  for(int t=0;t<4;t++)for(int j=0;j<4;j++)for(int i=0;i<16;++i){
   auto&g=tot[t][j][i];
   if(g[0])fprintf(stderr,"TICKET %d %d %d %lld %lld %lld %lld %lld %lld\n",t,j,i,g[0],g[1],g[2],g[3],g[4],g[5]);
  }
 }
} tickets;
