// Random projections of the outgoing arcs. Remember when each projection
// was left, so a change in a distant component need not hide a short cycle.
struct Marsh{
 static constexpr int M=256,L=1<<17;
 struct Entry { unsigned tag; int when; } hist[L];
 int mode=0,groups=0,span=0,first=0;
 unsigned key[M],dif[M];
 int bucket[505],prior[505],seen[505],stamp=0,hit[M],visit[M],total[M];
 int links[80],to[80],dirty[80],count=0,nd=0,checks=0;
 ll attempted=0,returned=0,all=0,closed=0,loss=0,control=0,changed=0,recovered=0,resyncs=0;
 double temp=0,weight=0;
 array<ll,3> snapshot{};
 bool rev=false,ready=false,live=false;
 unsigned mix(unsigned x)const{
  x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);
 }
 unsigned arc(int u,int v)const{return mix(u*509u+v+7);}
 Entry& entry(unsigned x){return hist[x&(L-1)];}
 void start(){
  mode=atoi(envs("MODE","0"));
  groups=min(N,mode&1?4:mode&2?32:mode&4?128:12);
  span=mode&8?9:mode&16?170:mode&32?1024:46;
  weight=mode&64?.48:mode&128?2.4:mode&256?6.:1.18;
  if(mode&512)weight=1.e7;
  if(mode&1048576)weight=0;
 }
 void align(const State&s,int now){
  if(ready&&rev==mirrored&&snapshot==array<ll,3>{s.cost,s.Gi,s.Ei})return;
  if(!ready||rev!=mirrored){
   rev=mirrored;first=now;
   for(int u=0;u<N;u++)bucket[u]=mode&1024?mix(u+1)%groups:s.pos[u]*groups/N;
   bucket[N]=groups-1;
  }
  for(int j=0;j<groups;j++)key[j]=mix(957123421u+j);
  for(int i=0;i<=N;i++){
   int u=i?s.p[i-1]:N,v=i==N?N:s.p[i];prior[u]=v;
   key[bucket[u]]^=arc(u,v);
  }
  snapshot={s.cost,s.Gi,s.Ei};ready=true;resyncs++;
 }
 void phase(double f,double t){
  live=f>=(mode&2048?.4:mode&4096?.65:.04)&&f<(mode&8192?.74:.993);
  temp=weight*t;
 }
 void add(int u,int v){
  if(seen[u]==stamp||prior[u]==v)return;
  seen[u]=stamp;
  int k=bucket[u];
  if(hit[k]!=stamp)dirty[nd++]=k,dif[k]=0,hit[k]=stamp;
  dif[k]^=arc(u,v)^arc(u,prior[u]);
  links[count]=u;to[count++]=v;
 }
 void check(const State&s){
  unsigned x[M];
  for(int j=0;j<groups;j++)x[j]=mix(957123421u+j);
  for(int i=0;i<=N;i++){
   int u=i?s.p[i-1]:N,v=i==N?N:s.p[i];
   if(prior[u]!=v)abort();
   x[bucket[u]]^=arc(u,v);
  }
  for(int j=0;j<groups;j++)if(x[j]!=key[j])abort();
  ++checks;
 }
 bool forbid(const State&s,const Move&m,int depth,double gain,int now){
  count=nd=0;
  if(!live||m.type)return false;
  if(depth<0)align(s,now);
  ++stamp;++attempted;
  auto X=[&](int q){return q?s.p[q-1]:N;};
  auto Y=[&](int q){return q<N?s.p[q]:N;};
  int a=m.a,b=m.b,c=m.c+1;
  // The final cuts have priority over any prior visit to the same tail.
  add(X(a),Y(b));add(X(b),Y(c));add(X(c),Y(a));
  seen[X(a)]=seen[X(b)]=seen[X(c)]=stamp;
  if(depth>=0)for(int d=depth;d<=prevDepth;d++)for(int j=0;j<3;j++){
   int u=tails[d][j];if(u<0)u=N;
   if(seen[u]!=stamp)add(u,Y(u==N?0:s.pos[u]+1));
  }
  int n=0;double score=0.;int cnt=0;
  for(int j=0;j<nd;j++){
   int k=dirty[j];if(!dif[k])continue;
   ++n;unsigned x=key[k]^dif[k];auto&e=entry(x);
   int dt=now-e.when;
   if(e.tag==x&&e.when>first&&dt<=span){
    ++cnt;
    score+=mode&16384?1.:1.-double(dt)/(span+1);
   }
  }
  changed+=n;recovered+=cnt;returned+=cnt>0;
  if(cnt&&cnt==n)++all;
  bool reject=cnt&&(mode&32768?cnt*2>=n:mode&65536?true:cnt==n)
     &&gain<temp*(mode&131072?score:score/n);
  if(mode&262144&&depth<0)reject=false;
  if(mode&524288&&depth>=0)reject=false;
  if(reject){++loss;return true;}
  return false;
 }
 void record(const State&s,int now){
  if(!live||!count){ready=false;return;}
  ++closed;
  for(int i=0;i<nd;i++){
   int k=dirty[i];
   if(!dif[k])continue;
   unsigned x=key[k];entry(x)={x,now};key[k]^=dif[k];
  }
  for(int i=0;i<count;i++)prior[links[i]]=to[i];
  snapshot={s.cost,s.Gi,s.Ei};count=0;
  if(mode&2097152)check(s);
 }
 void show(long it,long ok){
  fprintf(stderr,"marsh %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %d\n",it,ok,attempted,returned,all,closed,loss,changed,recovered,resyncs,checks);
 }
} marsh;
