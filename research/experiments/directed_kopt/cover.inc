// A cut c splits the order just before position c. One dummy agent closes the path.
// to[c] is the start of the segment reached from that cut's tail. right[j] ends the
// segment starting at j. No rotation is made during the exchange.
HX
struct Cover{
 using Bits=uint64_t;
 static constexpr int L=505;
 struct Range{int early,late;Bits pre[8];} table[9][L];
 Bits first[L][8],marks[8];
 int left[L],right[L],to[L],back[L],out[L],in[L],edges,words,arcs;
 int gain,risk;
 ll change;
 const State*s;
 void init(const State&z){
  s=&z;words=(N+63)>>6;arcs=0;
  memset(first[0],0,sizeof first[0]);
  for(int i=0;i<N;i++){
   int u=z.p[i];
   Range&x=table[0][i];x.early=lo[u]-i;x.late=hi[u]-i;
   memset(x.pre,0,sizeof x.pre);
   for(int v:pred[u]){
    int h=z.pos[v];x.pre[h>>6]|=1ULL<<(h&63);++arcs;
   }
   memcpy(first[i+1],first[i],sizeof first[0]);
   first[i+1][i>>6]|=1ULL<<(i&63);
  }
  for(int t=1;(1<<t)<=N;++t)for(int i=0;i+(1<<t)<=N;i++){
   auto&x=table[t][i];auto&a=table[t-1][i];auto&b=table[t-1][i+(1<<(t-1))];
   x.early=max(a.early,b.early);x.late=min(a.late,b.late);
   if(arcs)for(int w=0;w<words;w++)x.pre[w]=a.pre[w]|b.pre[w];
  }
  for(int i=0;i<=N;i++){
   out[i]=i?z.p[i-1]:N;in[i]=i<N?z.p[i]:N;
   to[i]=back[i]=i;
  }
  memset(marks,0,sizeof marks);
  marks[0]=1;marks[N>>6]|=1ULL<<(N&63);
  right[0]=N;left[N]=0;right[N]=0;left[0]=N;edges=2;
  gain=risk=0;change=0;
 }
 bool has(int i)const{return marks[i>>6]>>(i&63)&1;}
 void split(int i){
  if(has(i))return;
  int w=i>>6;Bits b=marks[w]&(~0ULL<<(i&63));
  if(!b){do b=marks[++w];while(!b);}
  int j=w*64+__builtin_ctzll(b),h=left[j];
  right[h]=i;right[i]=j;left[i]=h;left[j]=i;
  marks[i>>6]|=1ULL<<(i&63);++edges;
 }
 void fuse(int i){
  if(i==0||i==N||to[i]!=i)return;
  left[right[i]]=left[i];right[left[i]]=right[i];
  marks[i>>6]^=1ULL<<(i&63);--edges;
 }
 static uint32_t link(int u,int v){return u==N||v==N?0u:sr(u,v);}
 // An exchange inserts (out[a],in[to[b]]) and exposes a new tail. The
 // other edge is the provisional closing edge. Applying it again rolls back.
 void toggle(int a,int b){
  if(a==b)return;
  split(a);split(b);
  int i=to[a],j=to[b],u=out[a],v=out[b],x=in[i],y=in[j];
  unsigned p=link(u,y),q=link(v,x),r=link(u,x),z=link(v,y);
  gain+=int(p&131071)+int(q&131071)-int(r&131071)-int(z&131071);
  risk+=int(p>>17)+int(q>>17)-int(r>>17)-int(z>>17);
  to[a]=j;to[b]=i;back[i]=b;back[j]=a;
  fuse(a);fuse(b);
 }
 int next(int i)const{return right[to[i]];}
 int tail(int u)const{return u==N?0:s->pos[u]+1;}
 int head(int v)const{return v==N?N:s->pos[v];}
 // Every legal path contains all segments exactly once. Pairs stay in order
 // inside each segment. Only its new prefix changes its charge.
 int evaluate(){
  Bits used[8]={};
  ll bytes=0,dc=0;int time=0,x=0;
  while(to[x]!=N){
   int i=to[x],e=right[i],len=e-i;
   int t=31-__builtin_clz((unsigned)len),shift=time-i;
   auto&a=table[t][i];auto&b=table[t][e-(1<<t)];
   if(shift<max(a.early,b.early)||shift>min(a.late,b.late))return 2;
   if(arcs)for(int w=0;w<words;w++){
    if((a.pre[w]|b.pre[w])&first[i][w]&~used[w])return 3;
    used[w]|=first[e][w]^first[i][w];
   }
   dc+=(bytes-s->PO[i])*(s->PP[e]-s->PP[i]);
   bytes+=s->PO[e]-s->PO[i];
   time+=len;x=e;
  }
  if(time!=N)return 1;
  change=dc;
  return s->cost+dc>B?4:0;
 }
 double improvement()const{
  return logq((s->Gi+gain)*.001)-logq(s->G)-risk*.000002-change*INV_B;
 }
 vector<int> path()const{
  vector<int> p;p.reserve(N);
  for(int i=to[0];i!=N;i=to[right[i]])
   p.insert(p.end(),s->p.begin()+i,s->p.begin()+right[i]);
  return p;
 }
};
