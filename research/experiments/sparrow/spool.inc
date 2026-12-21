// Given desired u -> v, x is u's current successor, y precedes v.
// Choose a third cut (o,d) that also puts y -> d or o -> x into
// the route. The third new edge can be reopened by the usual chain.
// Each vertex has both historical and current candidate neighbors.
struct Spool{
 int mode=0,rate=0,count=0,history=0;
 double start=0,end=1,phase=0,factor=0,weight=0;
 ll seen=0,tried=0,scored=0,kept=0,paid=0,chosen=0;
 bool active=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  rate=mode&1?2:mode&2?9:mode&4?16:5;
  count=mode&8?1:mode&16?5:mode&32?9:3;
  history=mode&64?0:mode&128?16:mode&256?4:9;
  start=mode&512?.365:mode&1024?.67:.015;
  end=mode&2048?.61:mode&4096?.91:1.;
  factor=mode&8192?0.:mode&16384?.97:.68;
  weight=mode&32768?.32:mode&65536?1.85:1.;
 }
 void show(long it,long acc){
  fprintf(stderr,"spool %ld %ld %lld %lld %lld %lld %lld %lld\n",it,acc,seen,tried,scored,kept,paid,chosen);
 }
 bool choose(const State&s,Move&m,uint64_t bits,int i,int j,bool historic){
  if(phase<start||phase>end)return false;
  if((mode&131072)&&historic)return false;
  if((mode&262144)&&!historic)return false;
  if((mode&524288)&&!chronicle.active)return false;
  if((mode&1048576)&&chronicle.active)return false;
  ++seen;
  auto random=[&](){bits^=bits>>27;bits*=0x94d049bb133111ebULL;return unsigned(bits>>32);};
  if(int(random()>>28)>=rate)return false;
  ++tried;
  int u=s.p[i-1],v=s.p[j],x=i==N?N:s.p[i],y=j?s.p[j-1]:N;
  int nl=y==N?0:PREFN[y],nr0=x==N?0:nr[x];
  int left=0,right=0;
  double slope=s.invQG*.001;
  double best=(mode&2097152)?-1e6:(mode&4194304)?-.09*scal:-.39*scal;
  unsigned z1=junction[u][v],z0=junction[u][x]+junction[y][v];
  ll p=s.PP[j]-s.PP[i],q=s.PO[j]-s.PO[i];
  bool ok=false;
  auto test=[&](int k){
   if(i<j?(k>=i&&k<=j):(k<=j||k>=i))return;
   int a=min({i,j,k}),c=max({i,j,k}),b=i+j+k-a-c;
   if(WindowPenalty::distance(s.p[a],a+c-b)>8||WindowPenalty::distance(s.p[b],a)>8)return;
   int o=k?s.p[k-1]:N,d=k==N?N:s.p[k];
   unsigned w=junction[y][d],h=junction[o][x];
   unsigned prev=z0+junction[o][d],next=z1+w+h;
   int dg=int(next&524287)-int(prev&524287),dr=int(next>>19)-int(prev>>19);
   ll bill=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
   ++scored;
   double value=dg*slope-dr*.000002-weight*bill*INV_B;
   auto credit=[&](int r,int t,unsigned edge){
    if(r>=N||t>=N)return 0.;
    return res[r]+bid[t]-(edge&524287)*slope+(edge>>19)*.000002;
   };
   if(value<0)value+=min(-value*.90,factor*max(credit(y,d,w),credit(o,x,h)));
   if(mode&8388608)value-=.018*scal*min(24,min(b-a,c-b));
   if(value>best){
    best=value;ok=true;
    m.a=a;m.b=b;m.c=c-1;m.dGi=dg;m.dEi=dr;m.dC=bill;
   }
  };
  for(int a=0;a<count;a++){
   unsigned r=random();int t=r%max(1,recent.count);
   bool hist=recent.count>=4&&int(r>>28)<history;
   int o=hist&&x<N?chronicle.parent[x][t]:-1,d=hist&&y<N?recent.next[y][t]:-1;
   if((mode&16777216)&&a==0){
    if(nl)left=(r>>11)%min(6,nl);
    if(nr0)right=(r>>19)%min(6,nr0);
   }
   if(y<N&&(d<0||d==v)&&left<nl)d=PREF[24*y+left++]&65535;
   if(x<N&&(o<0||o==u)&&right<nr0)o=invQ[x][right++];
   if(d>=0)test(s.pos[d]);
   if(o>=0)test(s.pos[o]+1);
   if(ok&&(best>=0||(mode&33554432)))break;
  }
  if(ok){
   if(mode&67108864){
    Move h=m;deltaBlock(s,h);
    if(h.dGi!=m.dGi||h.dEi!=m.dEi||h.dC!=m.dC)abort();
    if(s.p[m.b]!=v&&s.at(m.c+1)!=v&&s.p[m.a]!=v)abort();
   }
   ++kept;active=true;
  }
  return ok;
 }
} spool;
static inline bool rewindMove(const State&s,Move&m,uint64_t bits,int i,int j,bool archive){
 return spool.choose(s,m,bits,i,j,archive);
}
