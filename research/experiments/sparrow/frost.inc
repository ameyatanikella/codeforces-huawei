// Methods with identical search behavior. Only skip an old prefix
// calculation when all nonnegative charges going away are zero, and
// the incoming charges on these positions are also zero.
struct Frost{
 int mode=0,method=0;
 long long moves=0,cases[5]={},slots[5]={},visible=0;
 void audit(const State&s,const WindowPenalty&w,const Move&m){
  moves++;
  int d=0;
  if(!w.freeAll)for(int i=0;i<N;i++){
   int u=s.p[i];
   if(w.LOK[i]!=lo[u]-i||w.HIK[i]!=i-hi[u]||w.weight[i]!=w.multiplier[u])abort();
   int x=w.multiplier[u]*w.distance(u,i);
   d+=x;
   if(x!=w.D[i]||(w.total&&w.prefix[i+1]!=d))abort();
  }
  if(d!=w.total)abort();
  ll o=s.PO[m.a],p=s.PP[m.a];
  for(int i=m.a;i<=m.c;i++){
   int u=s.p[i];o+=O[u];p+=PIN[u];
   if(s.pos[u]!=i||o!=s.PO[i+1]||p!=s.PP[i+1])abort();
  }
  if((moves&63)==0){
   ll g,e;fullGEi(s.p,g,e);if(g!=s.Gi||e!=s.Ei||fullCost(s.p)!=s.cost)abort();++visible;
  }
 }
 void classify(const WindowPenalty&w,const Move&m,int diff){
  int old=w.before(m),fee=old+diff;
  int j=w.freeAll?4:!old&&!fee?0:!fee?1:!old?2:3;
  ++cases[j];slots[j]+=m.c+1-m.a;
 }
 RNG alt{2692055};
 static constexpr int K=8;
 int order[K]={0,1,2,3,4,5,6,7},t=K,n=0;
 double spent[K]={},sum[K]={},sq[K]={};
 chrono::steady_clock::time_point start;
 void init(){
  method=mode=atoi(envs("MODE","0"));
 }
 void step(long it){
  auto now=chrono::steady_clock::now();
  if(it)spent[method]=max(1.,double(chrono::duration_cast<chrono::nanoseconds>(now-start).count()));
  if(t==K){
   if(it){
    ++n;
    for(int i:order){
     double z=clamp(100*log(spent[0]/spent[i]),-29.,29.);
     sum[i]+=z;sq[i]+=z*z;
    }
   }
   for(int i=K-1;i>0;i--)swap(order[i],order[alt.range(i+1)]);
   t=0;
  }
  method=order[t++];
  start=chrono::steady_clock::now();
 }
 void show(long it,long ok){
  fprintf(stderr,"frost %ld %ld %lld %lld",it,ok,moves,visible);
  for(int j=0;j<5;j++)fprintf(stderr," %lld %lld",cases[j],slots[j]);
  fprintf(stderr,"\n");
  if(n>1){
   fprintf(stderr,"glaze %d",n);
   for(int i=0;i<K;i++){
    double a=sum[i]/n,b=sqrt(max(0.,sq[i]/n-a*a)/(n-1));
    fprintf(stderr," %.3f %.3f",a,b);
   }
   fprintf(stderr,"\n");
  }
 }
} frost;
