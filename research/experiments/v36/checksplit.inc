static SplitBeam probe;
static long long all=0,partitions=0,legal=0,ok=0,paid=0,complexMoves=0,large=0;
static void verifySplit(int turn,int n,bool exact){
 State s=generateCase(n,turn,false);
 for(int k=0;k<75;++k){
  int p=randomBits.range(N-1);swap(s.p[p],s.p[p+1]);
  if(!precedence(s.p)||WindowPenalty::distance(s.p[p],p)>8||WindowPenalty::distance(s.p[p+1],p+1)>8)
    swap(s.p[p],s.p[p+1]);
 }
 s.init(vector<int>(s.p));
 WindowPenalty w;w.freeAll=turn%12==0;
 for(int u=0;u<N;u++)w.multiplier[u]=4+randomBits.range(17);
 w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
 w.total=w.prefix[N];assertState(s,w);
 for(double&z:shock)z=(randomBits.range(10000)-5000)/7500.;
 int tests=exact?42:55;
 for(int r=0;r<tests;r++){
  B=(r%3==0)?s.cost+randomBits.range(50000):1000000000000LL;INV_B=1./B;
  int a=randomBits.range(N-2);
  int e=a+3+randomBits.range(N-a-2);
  if(!exact)e=min(e,a+64);
  if(!r)a=0,e=min(64,N);
  int m=e-a,H=1+randomBits.range(m-1);
  if(!exact&&r%13==0)H=r%2?1:m-1;
  unsigned seed=randomBits.next();
  double coin=r%2?.003:.029,price=1.42,pressure=.00025,heat=r%3?.001:0;
  double best=0,delta=0;
  unsigned long long key=0;
  if(exact){
   for(unsigned bits=1;bits<(1u<<(m-1));bits+=2)if(__builtin_popcount(bits)==m-H){
    ++partitions;
    auto q=s.p;
    int at=a;
    for(int u=0;u<2;u++)for(int k=0;k<m;k++)if(int(bits>>k&1)==u)q[at++]=s.p[a+k];
    assert(at==e&&q[a+H-1]==s.p[e-1]&&q[a+H]==s.p[a]);
    int amount=checkPenalty(q,w);
    if(!precedence(q)||amount==w.forbidden||fullCost(q)>B)continue;
    ++legal;
    ll g=0,ec=0;fullGEi(q,g,ec);
    double d=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*double(fullCost(q)-s.cost)*INV_B-2e-6*(ec-s.Ei)-pressure*(amount-w.total);
    if(d+coin<=0)continue;
    double z=d+coin+heat*shock[(seed+(bits*11995408973635179863ULL>>48))&65535];
    if(z>best)best=z,key=bits,delta=d;
   }
  }
  probe.width=exact?SPLIT_CAP:1+randomBits.range(8);
  SplitBeam::Choice ans;
  bool chosen=probe.solve(s,w,a,e,H,coin,price,pressure,heat,seed,ans);
  if(exact){
   ++all;assert((best>0)==chosen);
   if(chosen)assert(ans.mask==key&&abs(ans.key-best)<1e-10&&abs(ans.gain-delta)<1e-10);
  }
  if(!chosen)continue;
  assert(1==(ans.mask&1)&&!(ans.mask>>(m-1)));
  assert(m-__builtin_popcountll(ans.mask)==H);
  State t=s;WindowPenalty v=w;
  SplitBeam::apply(t,v,ans);assertState(t,v);
  assert(t.p[a+H-1]==s.p[e-1]&&t.p[a+H]==s.p[a]&&t.cost<=B);
  ll g,ec;fullGEi(t.p,g,ec);
  double d=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*double(fullCost(t.p)-s.cost)*INV_B-2e-6*(ec-s.Ei)-pressure*(v.total-w.total);
  assert(abs(d-ans.gain)<1e-10&&d+coin>0);
  assert(abs(t.F()-s.F()-(price-1.)*double(t.cost-s.cost)/B-pressure*(v.total-w.total)-ans.gain)<1e-7);
  ++ok;paid+=v.total<w.total;complexMoves+=__builtin_popcountll(ans.mask&~(ans.mask>>1))>2;large+=!exact;
 }
}
int main(){
 T_START=chrono::steady_clock::now();
 for(int z=0;z<790;z++)verifySplit(z,4+randomBits.range(7),true);
 for(int z=0;z<165;z++)verifySplit(z,32+randomBits.range(64),false);
 printf("Exact decisions %lld, masks %lld, eligible %lld, selected %lld, lower charge %lld, three or more pairs %lld, large %lld\n",all,partitions,legal,ok,paid,complexMoves,large);
 assert(ok>1200&&paid>50&&complexMoves>30&&large>50);
}
