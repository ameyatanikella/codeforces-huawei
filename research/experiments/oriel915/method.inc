// Classify proposals and trace their consequences in the final route.
struct Attribution {
 struct Entry{
  long long tries=0,ok=0,called=0,took=0,ns=0,born=0,first=0,alive=0,old=0,settled=0,seen=0;
 } bins[8192];
 unsigned short origin[505][505],stamp[505][505];
 int prev[505]={},cat=0,phase=0,code=0,idx=0;
 void start(int t){
  cat=t;code=0;
 }
 void describe(uint64_t r,int hist,bool block){
  code=(hist!=0)+block*2;
  if(int((r>>56)&15)<activeP&&na)code+=4;
  else if((r&3)==0&&BADN)code+=8;
 }
 int which()const{return (phase<<8)|(cat<<5)|code;}
 int success=0;
 double raw=0;
 void init(const State&s){
  fill_n(prev,N,-1);
  for(int i=0;i+1<N;i++){
   prev[s.p[i]]=s.p[i+1];
   origin[s.p[i]][s.p[i+1]]=7000;
  }
 }
 void see(const State&s){
  int n=which()+((success-1)<<10);
  ++bins[n].took;
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];if(mirrored)swap(u,v);
   if(prev[u]==v)continue;
   prev[u]=v;stamp[u][v]=n;bins[n].born++;
   if(!origin[u][v]){origin[u][v]=n;bins[n].first++;}
  }
  prev[s.p[mirrored?0:N-1]]=-1;
 }
 void sample(const State&s){
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];if(mirrored)swap(u,v);
   bins[stamp[u][v]].alive++;
  }
 }
 void end(const State&s){
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];if(mirrored)swap(u,v);
   bins[stamp[u][v]].settled++;bins[origin[u][v]].seen++;
  }
  for(int i=0;i<8192;i++){
   auto &z=bins[i];
   if(z.tries||z.took||z.seen||z.settled)
   fprintf(stderr,"m %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",
     i,z.tries,z.ok,z.called,z.took,z.ns,z.born,z.first,z.alive,z.settled,z.seen);
  }
 }
 struct Tick{
  Attribution& b;unsigned long long start;
  Tick(Attribution&z,long it):b(z){
   b.success=0;b.cat=3;b.code=0;
   start=((it&15)==0)?now():0;
  }
  static unsigned long long now(){return chrono::steady_clock::now().time_since_epoch().count();}
  ~Tick(){
   Entry&item=b.bins[b.which()];
   item.tries++;
   if(start)item.ns+=now()-start;
   if(b.success)b.see(*b.state);
  }
 };
 State* state=nullptr;
} reach;
