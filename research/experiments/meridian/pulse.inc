// Each accepted edit changes the opportunity cost at both ends of
// its new boundaries. Revisit a sample of such requests while they
// are current instead of waiting for a full pass over the vertices.
struct Pulse{
 int row[512],size=0,cap,weight,mode;
 unsigned at=0;
 void init(int m){
  mode=m;cap=m&16?12:m&32?192:56;weight=m&4?2:m&8?10:5;
 }
 void edge(const State&s,int k){
  if(k<=0||k>=N)return;
  row[at++&511]=s.p[k-1]+(s.p[k]<<10);
  if(size<cap)++size;
 }
 void record(const State&s,const Move&m){
  edge(s,m.a);edge(s,m.c+1);
  if(m.type==1){edge(s,m.c);edge(s,m.a+1);}
  else{
   edge(s,m.a+m.c+1-m.b);
   if(m.type==2)edge(s,m.a+m.c+1-m.j);
  }
 }
 int pick(const State&s,int&u,uint64_t r){
  if(!size||int(r>>31&15)>=weight)return -1;
  unsigned w=unsigned(r)*0x9e3779b9u;
  int pair=row[(at-1-((w>>16)*size>>16))&511];
  if(mode&64){
   int alt=row[(at-1-((w&65535)*size>>16))&511];
   auto debt=[&](int h){
    int a=h&1023,b=h>>10;
    unsigned e=junction[a][b];
    return res[a]+bid[b]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
   };
   if(debt(alt)>debt(pair))pair=alt;
  }
  int x=pair&1023,y=pair>>10;
  if((mode&2)&&(w&128)){
   int k=s.pos[x]+((w&64)?2:-1);
   if(k>0&&k<N)x=s.p[k-1],y=s.p[k];
  }
  if((mode&1)&&(w&1)&&nr[y]){
   int k=min(8,nr[y]);
   u=invQ[y][min(int((w>>1)&15)%k,int((w>>8)&15)%k)];
   return y;
  }
  u=x;return -1;
 }
} pulse;
