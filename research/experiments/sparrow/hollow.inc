// Remember only cut tails from committed rotations. A successful
// chain unwinds after all moves, so use agent ids for earlier levels.
struct Hollow{
 int mode=0;
 unsigned now=256,stamp[505];
 int ring[256],size=0;
 void put(int x){
  if(x<0||x>=N)return;
  ring[++now&255]=x;
  stamp[x]=now;
  if(size<256)++size;
  COUNT
 }
 void save(const State&s,const Move&m){
  put(s.at(m.a-1));put(s.at(m.a+m.c-m.b));put(s.at(m.c));
 }
 void sample(const State&s,int &u,uint64_t r){
  if(!size||!(mode&7)||int((r>>7)&7)>=(mode&32?1:mode&64?4:2))return;
  int span=min(size,mode&8?12:mode&16?156:48);
  int x=ring[(now-((((r>>10)&65535)*span)>>16))&255];
  if((mode&7)==2||(mode&7)==4){
   if((mode&7)==2&&now-stamp[u]>=unsigned(span))return;
   x=int((((r>>10)&1048575)*N)>>20);
  }else if((mode&7)==3){
   int k=s.pos[x]+((r&16)?1:-1)*(mode&128?1:1+int(r>>5&3));
   if(k<0||k>=N)return;
   x=s.p[k];
  }
  TEST
  u=x;
 }
} hollow;
