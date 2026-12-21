// At layer k, all jobs before k-A have been consumed, none after
// k+63-A has been consumed, and the 64 jobs in between have an arbitrary
// occupancy pattern. Crossing a job pays for that ordered pair immediately.
struct Stream {
 using U64=uint64_t;
 struct Bits{
  U64 a[10];
  void set(int i){a[(i+64)>>6]|=1ull<<(i&63);}
  U64 read(int f){unsigned r=f&63;auto p=a+((f+64)>>6);return (p[0]>>r)|((p[1]<<(63-r))<<1);}
 } pre[505],pref[505];
 static constexpr int W=8192;
 struct Line{U64 m;int v;double d;};
 struct Back{short from,who;};
 Line t[2][W];
 Back hist[505][W];
 double val[505][505],toll[505],slope,unit;
 U64 visit[W],tag[505],pr[64],allow[505],due[505];
 int id[505],pos[505],e[505],h[505],off,mark[W],at[W],epoch=0;
 ll po[505],pp[505],o[505],p[505];
 double rank[W],z[W],dice[2048];
 int width=atoi(envs("WIDTH","800")),q=atoi(envs("DEG","17")),extra=atoi(envs("EXTRA","1")),order=atoi(envs("DR","2")),lag=atoi(envs("LAG","32")),spice=atoi(envs("SPAN","0")),lim=atoi(envs("CAP","6"));
 double spread=atof(envs("FEE",".14")),eta=atof(envs("ETA",".045")),th=atof(envs("ALPHA",".26")),dist=atof(envs("TAX",".1")),path=atof(envs("RARE","0"));
 ll calls=0,visits=0,checked=0,joined=0,won=0;
 Stream(){RNG r(1497);for(auto&b:tag)b=r.next()*0x9e3779b97f4a7c15ull;}
 void init(const State&s,bool rev){
  unit=.001+38*min(.01,s.invQG);slope=.001*s.invQG;
  auto arc=[&](int i,int j){uint32_t x=rev?junction[id[j]][id[i]]:junction[id[i]][id[j]];
   return ((x&524287)*slope-.000002*(x>>19))/unit;};
  memset(pre,0,sizeof(pre));memset(pref,0,sizeof(pref));
  for(int i=0;i<N;i++){
   int u=id[i]=s.p[rev?N-1-i:i];pos[u]=i;
   e[i]=rev?N-hi[u]-1:lo[u];h[i]=rev?N-lo[u]-1:hi[u];
   o[i]=rev?PIN[u]:O[u];p[i]=rev?O[u]:PIN[u];
   po[i+1]=po[i]+o[i];pp[i+1]=pp[i]+p[i];
  }
  id[N]=N;
  for(int i=0;i<N;i++)for(int a:(rev?succ[id[i]]:pred[id[i]]))pre[i].set(pos[a]);
  for(int i=0;i<=N;i++){
   int j=i==N?0:i+1,a=id[i],b=id[j];
   double x=arc(i,j);
   toll[i]=i==N||j==N?0.:.5*(1-th)*(x+(rev?bid[a]-res[b]:res[a]-bid[b])/unit)+th*(rev?bid[a]:res[a])/unit;
  }
  for(int i=0;i<=N;i++){
   int a=i==N?0:i+1;
   double key[64];int v[64],n=0;
   for(int j=max(0,a-64);j<=min(N,a+64);j++){
    int b=j?j-1:N;
    double x=val[i][j]=arc(i,j)-arc(b,j)+toll[b]-toll[i];
    if(i==j||j==a||j==N)continue;
    if(i==N&&e[j])continue;
    if(i<N&&e[i]+1>h[j])continue;
    double d=x-dist*(.024*abs(a-j)+.22*min(4,max({0,e[j]-a,a-h[j]})));
    if(n==q&&d<=key[q-1])continue;
    int k=min(n,q-1);
    while(k&&d>key[k-1])key[k]=key[k-1],v[k]=v[k-1],--k;
    key[k]=d;v[k]=j;n=min(n+1,q);
   }
   for(int k=0;k<n;k++)pref[i].set(v[k]);
  }
 }
 static int first(U64 a){return __builtin_ctzll(a);}
 static U64 loMask(int i){return i>=64?~0ull:(1ull<<i)-1;}
 void sweep(State&s,RNG&r,bool rev,double stop){
  init(s,rev);calls++;
  double fee=spread*(.4+1.2*r.uni()),amp=eta*1.8*r.uni(),cb=INV_B/unit;
  for(int i=0;i<2048;i++)dice[i]=amp*shock[r.next()&65535];
  int A=lag+(spice?r.range(2*spice+1)-spice:0);
  U64 tail=loMask(N)<<A;
  Line*x=t[0],*y=t[1];
  int n=1,last=-1,owner=0,which=0;double high=1e-9;
  x[0]={tail,N,0};
  for(int k=0;k<N&&n;k++){
   if(!(k&3)&&elapsed()>=stop)break;
   int f=k-A;U64 ok=0,left=1;
   for(int j=max(f,0);j<N&&j<f+64;j++){
    int w=j-f;pr[w]=pre[j].read(f);
    if(e[j]<=k&&k<=h[j])ok|=1ull<<w;
    if(h[j]<=k)left|=1ull<<w;
   }
   U64 add=f+64<N?1ull<<63:0;
   tail=(tail>>1)|add;tail&=~loMask(A);
   int num=0;visits+=n;epoch++;
   for(int a=0;a<n;a++){
    auto &l=x[a];U64 b=l.m;int u=l.v;
    U64 heads=b&~(b<<1),tryset=b&left;
    if(!tryset){
     tryset=heads|pref[u].read(f);
     if(extra==1)tryset|=(b&-b)<<1;
     if(extra==2)tryset|=heads<<1;
     tryset&=b;
    }else if(tryset&(tryset-1))continue;
    tryset&=ok;
    while(tryset){
     int w=first(tryset),j=f+w;tryset&=tryset-1;
     if(b&pr[w])continue;
     U64 old=b^(1ull<<w),c=(old>>1)|add;
     int g=__builtin_popcountll(c&~(c<<1));if(g>lim)continue;
     ll C=0;
     for(U64 earlier=b&loMask(w);earlier;){
      int st=first(earlier),en=first(~earlier&(~0ull<<st));
      C+=(pp[f+en]-pp[f+st])*o[j]-(po[f+en]-po[f+st])*p[j];
      earlier&=~0ull<<en;
     }
     double d=l.d+val[u][j]-cb*C;
     checked++;
     if(c==tail){
      joined++;
      double val0=d+val[j][k+1];
      if(val0>high)high=val0,last=k,owner=a,which=j;
     }
     U64 v=(c^tag[j])*0x9e3779b97f4a7c15ull;
     int hh=(v>>32)*width>>32;
     double score=d-fee*g+dice[r.next()&2047]+(j==u+1?path:0.);
     if(mark[hh]==epoch){if(score<=rank[hh])continue;}
     else mark[hh]=epoch,at[hh]=num++;
     int i=at[hh];
     rank[hh]=score;y[i]={c,j,d};
     hist[k][i]={(short)a,(short)j};
    }
   }
   swap(x,y);n=num;
  }
  if(last<0)return;
  auto ans=s.p;
  for(int i=last;i>=0;i--){
   ans[rev?N-1-i:i]=id[which];
   if(i){auto b=hist[i-1][owner];owner=b.from;which=b.who;}
  }
  if(!validOrder(ans))abort();
  if(fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s),won++;
 }
 void apply(State&s,RNG&r,double end){
  while(elapsed()<end)sweep(s,r,order==2?r.range(2):order,end);
 }
};
