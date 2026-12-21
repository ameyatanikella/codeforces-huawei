// Independently collect how long a link survives and how often it is
// recovered. Sample one route periodically. Rank both endpoints by
// earlier service, including alternatives outside the candidate tables.
struct Cinder{
 static constexpr int K=8;
 struct Arc{int count,last,times,peak,streak;};
 Arc hit[505][505];int used[505*505],len=0;
 struct List{
  int n,id[K];double key[K];
  void add(int v,double scale){
   if(n==K&&scale<=key[K-1])return;
   int i=min(K-1,n);
   while(i&&key[i-1]<scale){key[i]=key[i-1];id[i]=id[i-1];--i;}
   key[i]=scale;id[i]=v;n=min(K,n+1);
  }
 };
 List out[505],in[505];int mode=0,count=0,period=1024,rate=5;
 bool on=false,flipped=false;
 ll trials=0,called=0,older=0,sent=0,kept=0,wins=0,extra=0,chosen=0,scored=0;
 bool phase=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  rate=mode&1?2:mode&2?10:mode&4?16:5;
  period=mode&8?256:mode&16?4096:1024;
 }
 void update(const State&s,int it,double f){
  if((it&(period-1))==0&&(!(mode&32)||f<.21)){
   ++count;
   for(int i=1;i<N;i++){
    int u=s.p[i-1],v=s.p[i];if(mirrored)swap(u,v);
    Arc&h=hit[u][v];
    if(!h.count)used[len++]=u*512+v;
    if(h.last!=count-1||!h.count)++h.times,h.streak=0;
    h.peak=max(h.peak,++h.streak);
    h.count++;
    h.last=count;
   }
  }
  if(f<(mode&64?.05:mode&128?.53:.194))return;
  if(on&&mirrored==flipped&&((it&65535)||(mode&32)))return;
  on=true;flipped=mirrored;
  for(int u=0;u<N;u++)out[u].n=in[u].n=0;
  for(int j=0;j<len;j++){
   int u=used[j]>>9,v=used[j]&511;
   Arc h=hit[u][v];
   if(mirrored)swap(u,v);
   double a=double(h.last)/count;
   double key=double(h.count)*(h.times+1)*(.06+a*a*a);
   if(mode&256)key=h.count;
   if(mode&512)key=h.times;
   if(mode&1024)key=h.peak;
   if(mode&2048)key=double(h.count)*h.times;
   if(mode&4096)key=h.times*(.02+a*a*a*a);
   if(mode&8192)key*=a*a*a*a*a*a;
   if(mode&16384)key/=max(.03,a);
   if((mode&32768)&&s.pos[v]==s.pos[u]+1)continue;
   out[u].add(v,key);in[v].add(u,key);
  }
 }
 int mix(const State&s,int u,int code,uint64_t r,bool fast){
  if(!on||(mode&65536&&fast)||(mode&131072&&!fast)||(mode&262144))return code;
  ++trials;
  if(int(r>>12&15)>=rate)return code;
  const List&l=out[u];
  if(l.n<2)return code;
  int cap=min((mode&524288)?3:mode&1048576?8:5,l.n);
  int a=(r>>24&255),x=(mode&2097152)?0:(mode&4194304)?a*cap>>8:a*(a*cap)>>16;
  int v=l.id[x];
  if(s.pos[v]==s.pos[u]+1)v=l.id[x+1<cap?x+1:0];
  ++called;
  if((code&65535)!=v)++older;
  phase=true;
  int bits=0;
  if(mode&8388608){
   int i=s.pos[u],j=s.pos[v];
   ll po=s.PO[j]-s.PO[i+1],pp=s.PP[j]-s.PP[i+1];
   double dx=INV_B*(po*PIN[u]-pp*O[u])+.0004*WindowPenalty::distance(u,j-(i<j));
   double dy=INV_B*(pp*O[v]-po*PIN[v])+.0004*WindowPenalty::distance(v,i+(i<j));
   bits=(dx<dy?1:2)<<16;
  }
  return bits|v;
 }
 void show(long a,long n){fprintf(stderr,"cinder %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",a,n,trials,called,older,sent,kept,wins,extra,chosen,scored);}
} cinder;
