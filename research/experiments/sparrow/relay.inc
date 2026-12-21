// Exchange two substrings without requiring the first to end in the
// position vacated by the second. Costs on disjoint cuts separate into
// an insertion term, a substitution term and one crossing correction.
struct Relay{
 int mode=0,mx=4,K=10;
 int attempted=0,accepted=0,checks=0,improved=0,layer=0;
 unsigned old[505];int p[505],pos[505];
 double unit;
 struct Item{double key,value;int i,j;ll cross;};
 struct List{
  Item v[20];int n=0;
  void insert(Item x,int K){
   if(n==K&&x.key<=v[n-1].key)return;
   int t=min(n++,K-1);
   n=min(n,K);
   while(t&&v[t-1].key<x.key)v[t]=v[t-1],--t;
   v[t]=x;
  }
 };
 int dist(int v,int k){return max({0,lo[v]-k,k-hi[v]});}
 void start(int opt,const State&s){
  mode=opt;unit=.001+38*min(.01,s.invQG);
  mx=mode&1?7:mode&2?2:4;K=mode&4?4:mode&8?18:9;
 }
 bool attempt(State&s,WindowPenalty&w,RNG&r,double temp,double price,double penalty){
  attempted++;
  int a=r.range(N);
  if((mode&16)&&BADN&&r.range(4)<3)a=(s.pos[BADA[r.range(BADN)]]+1)%N;
  int h=min(N-a,1+r.range(1+r.range(mx))),b=a+h;
  auto get=[&](int i){return (unsigned)i<(unsigned)N?s.p[i]:N;};
  for(int j=0;j<=N;j++)old[j]=junction[get(j-1)][get(j)];
  ll ox=s.PO[b]-s.PO[a],px=s.PP[b]-s.PP[a];
  auto sum=[&](unsigned l,unsigned q){
   return (int(l&524287)-int(q&524287))*s.invQG*.001-(int(l>>19)-int(q>>19))*2e-6;
  };
  auto val=[&](int i,int j){return junction[get(i-1)][get(j)];};
  List one,two;
  int lo0=0,hi0=N;
  for(int z=a;z<b;z++){
   lo0=max(lo0,lo[s.p[z]]+a-z-6);
   hi0=min(hi0,hi[s.p[z]]+a-z+6+h);
  }
  int left=0,right=N;
  if(!(mode&32))for(int t=a;t<b;t++){
   for(int u:pred[s.p[t]])if(s.pos[u]<a)left=max(left,s.pos[u]+1);
   for(int u:succ[s.p[t]])if(s.pos[u]>=b)right=min(right,s.pos[u]);
  }
  double price0=price*INV_B;
  for(int k=max(left,lo0);k<=min(right,hi0);k++)if(k<a||k>b){
   ll cost=(s.PO[k]-s.PO[a])*px-(s.PP[k]-s.PP[a])*ox;
   double raw=sum(val(k,a)+val(b,k),old[k])-cost*price0;
   int l=k-(k>b?h:0);
   int d=dist(s.p[a],l)+dist(s.p[b-1],l+h-1);
   double key=raw-unit*.06*min(8,d);
   if(mode&64)key+=temp*shock[r.next()&65535]*.65;
   one.insert({key,raw,k,k,0},K);
  }
  if(!one.n)return false;
  for(int c=0;c<N;c++)if(c<a||c>b){
   int u=s.p[c];
   if(dist(u,a)>mx+5)continue;
   int t=c<a?min(a-1,c+mx):min(N,c+mx);
   unsigned add=val(a,c),sub=old[a]+old[b]+old[c];
   for(int d=c+1;d<=t;d++){
    int v=s.p[d-1];
    if(dist(v,a+(d-c)-1)>mx+5)continue;
    ll oy=s.PO[d]-s.PO[c],py=s.PP[d]-s.PP[c];
    ll fixed=(s.PO[a]-s.PO[c])*py-(s.PP[a]-s.PP[c])*oy;
    ll cross=ox*py-oy*px;
    double raw=sum(add+val(d,b)+val(c,d),sub+old[d])-fixed*price0;
    double key=raw-cross*price0*(c>a);
    int z=a-(c<a?d-c:0);
    key-=.06*unit*min(7,dist(u,z)+dist(v,z+d-c-1));
    if(mode&64)key+=temp*shock[r.next()&65535]*.65;
    two.insert({key,raw,c,d,cross},K);
   }
  }
  double best=0;int debt=0;
  vector<int>ans;
  double coin=temp*coins[r.next()&4095];
  for(int i=0;i<one.n;i++)for(int j=0;j<two.n;j++){
   auto&x=one.v[i];auto&y=two.v[j];
   int k=x.i,c=y.i,d=y.j;
   if(k>=c&&k<=d)continue;
   int correction=(c>a)+(k<a)-(k<c);
   double val0=x.value+y.value-price0*correction*y.cross;
   double pay=(mode&128)?temp*coins[r.next()&4095]:coin;
   if(val0+penalty*w.total+pay<=best)continue;
   int z=a-(c<a?d-c:0)+(k<a?h:0);
   int sk=k-(k>b?h:0)+(k>a?d-c:0)-(k>d?d-c:0);
   int fine=0;
   for(int t=c;t<d;t++)fine+=w.multiplier[s.p[t]]*dist(s.p[t],z+t-c);
   for(int t=a;t<b;t++)fine+=w.multiplier[s.p[t]]*dist(s.p[t],sk+t-a);
   if(val0+penalty*(w.total-fine)+pay<=best)continue;
   ++checks;
   int u=0;
   auto put=[&](int i,int j){for(;i<j;i++)p[u++]=s.p[i];};
   int next=0;
   for(int h0=0;h0<3;h0++){
    int t0=505;
    if(a>=next)t0=a;
    if(c>=next)t0=min(t0,c);
    if(k>=next)t0=min(t0,k);
    put(next,t0);
    if(t0==a)put(c,d),next=b;
    if(t0==c)next=d;
    if(t0==k){
     put(a,b);if(k<N)put(k,k+1);
     next=k+1;
    }
   }
   put(next,N);if(u!=N){fprintf(stderr,"count %d %d cuts %d %d %d %d %d\n",u,N,a,b,c,d,k);abort();}
   bool ok=true;int bad=0;
   for(int z=0;z<N;z++){
    int v=p[z];pos[v]=z;int q=dist(v,z);
    if(q>8){ok=false;break;}
    bad+=w.multiplier[v]*q;
   }
   if(!ok||val0+penalty*(w.total-bad)+pay<=best)continue;
   for(int z=0;z<N&&ok;z++)for(int v:succ[z])if(pos[z]>=pos[v]){ok=false;break;}
   if(!ok)continue;
   vector<int>P(p,p+N);ll cost=fullCost(P);if(cost>B)continue;
   ll G0,E0;fullGEi(P,G0,E0);
   double exact=logq(G0*.001)-logq(s.G)-(E0-s.Ei)*.000002-price0*(cost-s.cost);
   if(mode&32768){
    double raw=(G0-s.Gi)*s.invQG*.001-(E0-s.Ei)*.000002-price0*(cost-s.cost);
    if(abs(raw-val0)>1e-9||(!bad&&!validOrder(P))){
     fprintf(stderr,"value %.10g %.10g cost %lld valid %d debt %d cuts %d %d %d %d %d\n",raw,val0,cost-s.cost,validOrder(P),bad,a,b,c,d,k);
     abort();}
   }
   double score=exact+pay+penalty*(w.total-bad);
   if(score>best)ans=std::move(P),debt=bad,best=score;
  }
  if(!best||ans.empty())return false;
  accepted++;
  s.init(ans);
  w.init(s);w.total=debt;
  if(debt)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  if(!debt)offerBest(s);
  return true;
 }
 void run(State&s,RNG&r,double stop,int mode){
  start(mode,s);WindowPenalty w;
  fill_n(w.multiplier,N,1);w.init(s);w.total=0;
  double begin=elapsed(),alpha=mode&256?.022:mode&512?.065:.039;
  double last=BEST_F;
  refreshValues(s);refreshBad(s);
  for(int z=0;;z++){
   double f=(elapsed()-begin)/(stop-begin);
   if(f>=1)break;
   double T=alpha*pow(.34,f);
   if(mode&1024)T=.001;
   if(z&&!(z&255)){
    if(w.total||mode&2048)s=BEST,w.total=0,w.init(s);
    refreshBad(s);
   }
   attempt(s,w,r,unit*T,1.,(mode&4096?.035:mode&8192?.1:1.)*unit);
   if(BEST_F>last)last=BEST_F,improved++;
  }
  fprintf(stderr,"tries %d checks %d accepted %d best %d\n",attempted,checks,accepted,improved);
 }
} relay;
