// This file belongs to the independent tests. Compile with -DSOLVER=... .
#include <cassert>
#include <random>
#include <cmath>
#include <iostream>
#define main solveRoute
#include SOLVER
#undef main
static RNG randomBits(824619179);
static std::mt19937 shuffler(3107823);
static long long turns=0,probed[3]={},relaxed[3]={},chains=0,closed=0,depths=0,plans=0,unitsChecked=0,prefixPaths=0;
static Band beam;
static int countArc(int u,int v){return (u<0||v<0)?0:SR[u*N+v];}
static State generateCase(int n,int type,bool linear){
 N=n;lo.resize(n);hi.resize(n);pred.assign(n,{});succ.assign(n,{});
 SR.resize(n*n);Qsum=1.;QG_EST=0.;L0=1+randomBits.range(200000);
 O.resize(n);PIN.resize(n);POUT.resize(n);Qv.resize(n);U=0;
 for(int u=0;u<n;u++){
  Qv[u]=randomBits.range(100000)/1000.;Qsum+=Qv[u];
  O[u]=randomBits.range(50001);PIN[u]=1+randomBits.range(10000);POUT[u]=1+randomBits.range(10000);
  int rw=type%4==0?n:1+randomBits.range(max(1,n/2));
  lo[u]=max(0,u-(type%4?randomBits.range(rw+1):n));
  hi[u]=min(n-1,u+(type%4?randomBits.range(rw+1):n));
  for(int v=0;v<n;v++){
   SR[u*n+v]=uint32_t(v==u?0:(linear?56000:randomBits.range(100001)))|(randomBits.range(1001)<<17);
   if(type%3&&v>u&&randomBits.range(n)<(type%3==1?1:min(n-1,7))){
    pred[v].push_back(u);succ[u].push_back(v);
   }
  }
 }
 B=n>20?1000000000000000LL:990001234567LL;INV_B=1./B;
 U=Qsum+100*(n-1);QG_EST=U;propagateWindows();
#ifdef PACKED_FIELDS
 for(int i=0;i<N;i++)data0[i]={int(O[i]),int(PIN[i]),int16_t(lo[i]),int16_t(hi[i])};
#endif
 fill_n(res,N,0.);fill_n(bid,N,0.);toll=.15;slotPrices();edgePrices(1./U);makeCandidates();
 initQ(12);BADN=na=0;rare=12;activeP=6;recent.count=0;recent.slot=0;
 fill_n(coalFwd,N,1);fill_n(coalBwd,N,1);fill_n(trust,N,0);
 vector<int>p(n);iota(p.begin(),p.end(),0);
 State a;a.init(p);assert(validOrder(p));BEST=a;BEST_F=a.F();return a;
}
static double tangent(const State&a,const vector<int>&b){
 ll g=0,r=0,c=0,o=L0;
 for(int i=0;i<N;i++){
  int x=b[i];c+=o*PIN[x]+O[x]*POUT[x];o+=O[x];
  if(i){
   uint32_t y=countArc(b[i-1],x);
   g+=y&131071;r+=y>>17;
  }
 }
 return (g-a.Gi)*.001*a.invQG-(r-a.Ei)*.000002-(c-a.cost)*INV_B;
}
static void inspectSmall(){
 int solved=0,all=0;
 for(int z=0;z<175;z++){
  auto a=generateCase(3+randomBits.range(6),z,z%3!=2);
  net.n=0;bool prefixOK[256]={},arcOK[256][8]={};
  prefixOK[0]=true;
  auto put=[&](const vector<int>&p){
   int mask=0;
   for(int i=0;i<N;i++){
    arcOK[mask][p[i]]=true;
    mask|=1<<p[i];prefixOK[mask]=true;
    net.p[net.n][i]=p[i];
   }
   ++net.n;
  };
  put(a.p);
  for(int j=0;j<45;j++){
   auto p=a.p;
   for(int e=0;e<70;e++){
    int r=randomBits.range(N-1);
    if(!isAnc(p[r+1],p[r]))swap(p[r],p[r+1]);
   }
   put(p);
  }
  auto p=a.p;double opt=0.,full=0.;
  do{
   if(!validOrder(p))continue;
   ++prefixPaths;double d=tangent(a,p);full=max(full,d);
   bool ok=true;int mask=0;
   for(int x:p){
#ifdef ONLY_SEEN
    ok&=arcOK[mask][x];
#endif
    mask|=1<<x;ok&=prefixOK[mask];
   }
   if(ok)opt=max(opt,d);
  }while(next_permutation(p.begin(),p.end()));
  auto b=a;net.solve(b,1.e6);assert(validOrder(b.p)&&b.F()+1e-11>=a.F());
  if((z%3!=2||b.p!=a.p)&&abs(tangent(a,b.p)-opt)>1e-9){
   cerr<<"trellis disagreement on test "<<z<<" expected "<<opt<<" saw "<<tangent(a,b.p)<<endl;abort();
  }
  if(b.p!=a.p)solved++;
  if(N<=6){
   fill_n(beam.brk,N,1);beam.width=1024;beam.degree=24;beam.margin=10000.;
   for(int rev=0;rev<2;rev++){
    auto q=a;beam.scan(q,randomBits,0,N,rev,1.e6);
    assert(validOrder(q.p)&&q.F()+1e-11>=a.F());
    if(z%3!=2||q.p!=a.p)assert(abs(tangent(a,q.p)-full)<1e-9);
    all++;
   }
  }
 }
 printf("Trellis 175 exact neighborhood comparisons, %d improved. Small beam comparisons %d. Feasible permutations %lld.\n",solved,all,prefixPaths);
}
static bool precedence(const vector<int>&p){
 int rank[505];
 for(int i=0;i<N;i++)rank[p[i]]=i;
 for(int v=0;v<N;v++)for(int j:succ[v])if(rank[v]>=rank[j])return false;
 return true;
}
static int checkPenalty(const vector<int>&p,const WindowPenalty&w){
 int sum=0;
 for(int i=0;i<N;i++){
  int u=p[i],d=max({0,lo[u]-i,i-hi[u]});
  if(d>8)return w.forbidden;
  sum+=d*w.multiplier[u];
 }
 return sum;
}
static void assertState(const State&a,const WindowPenalty&w){
 State x;x.init(a.p);
 assert(x.pos==a.pos&&x.PP==a.PP&&x.PO==a.PO);
 assert(x.cost==a.cost&&x.Gi==a.Gi&&x.Ei==a.Ei);
 assert(precedence(a.p)&&checkPenalty(a.p,w)==w.total);
 int p=0;
 for(int i=0;i<N;i++){
  int u=a.p[i],dis=max({0,lo[u]-i,i-hi[u]});
  assert(w.D[i]==w.multiplier[u]*dis);
  p+=w.D[i];assert(!w.total||w.prefix[i+1]==p);
 }
}
static void inspectMove(State&a,WindowPenalty&w,Move m){
 auto q=a.p;
 if(m.type==0)rotate(q.begin()+m.a,q.begin()+m.b,q.begin()+m.c+1);
 else if(m.type==1)swap(q[m.a],q[m.c]);
 else{
  int j=m.a;
  for(int i=m.j;i<=m.c;i++)q[j++]=a.p[i];
  for(int i=m.b;i<m.j;i++)q[j++]=a.p[i];
  for(int i=m.a;i<m.b;i++)q[j++]=a.p[i];
 }
 ll g,r;fullGEi(q,g,r);
 assert(m.dC==fullCost(q)-a.cost&&g-a.Gi==m.dGi&&r-a.Ei==m.dEi);
 bool legal=precedence(q);
 assert(legal==(m.type==0?precedenceBlock(a,m):m.type==1?precedenceSwap(a,m):fourPrec(a,m)));
 if(!w.total)assert(feasibleMove(a,m)==validOrder(q));
 int d=checkPenalty(q,w);auto no=[](int){return false;};
 int e=w.delta(a,m,w.before(m),no);
 assert(d==w.forbidden?e==w.forbidden:d-w.total==e);
 probed[m.type]++;
 if(!legal||d==w.forbidden)return;
 relaxed[m.type]++;
 if(!m.type&&randomBits.range(4)==0){
  chains++;
  State before=a;int prev=w.total;
  double price=.62+.99*randomBits.uni(),fee=0.000003,coin=.0001+.003*randomBits.uni();
  double room=deltaF(a,m,1,price)+coin;
  prevDepth=randomBits.range(8);if(prevDepth)depths++;
  ++tick;
  bool ok=chainStep(a,w,m,room,price,fee,prevDepth);
  if(ok){
   closed++;double gain=a.F()-before.F()-(price-1.)*(a.cost-before.cost)*INV_B-fee*(w.total-prev);
   assert(gain+coin>=-1.e-9);
  }else assert(a.p==before.p&&w.total==prev);
  assertState(a,w);
 }else if(randomBits.range(6)==0){
  applyMove(a,m);w.update(a,m,e);assert(a.p==q);assertState(a,w);
 }
}
static void inspectBand(const State&a){
 int l=0,r=N;
 if(N>65&&randomBits.range(3)){
  l=randomBits.range(N-15);r=l+2+randomBits.range(N-l-1);
 }
 int stride=1+(r-l)/118;
 int rev=randomBits.range(2);
 fill_n(beam.brk,N,0);
 for(int j=l+stride;j<r;j+=stride)beam.brk[j-1]=1;
 beam.prepare(a,randomBits,l,r,rev);int m=beam.units;
 vector<int>seq(m);iota(seq.begin(),seq.end(),0);
 if(randomBits.range(2))shuffle(seq.begin(),seq.end(),shuffler);
 else {int i=randomBits.range(m),j=randomBits.range(m);swap(seq[i],seq[j]);}
 ll price=0;double value=0.;auto rem=Band::prefix(m);
 int prev=m,len=0;bool feasible=true;
 for(int i:seq){
  auto&z=beam.job[i];
  if(z.early>len||z.late<len||(z.pred&rem))feasible=false;
  len+=z.len;
  for(int j=0;j<i;j++)if(rem.has(j))price+=z.o*beam.job[j].p-z.p*beam.job[j].o;
  value+=beam.value[prev][i];prev=i;rem.del(i);
 }
 value+=beam.value[prev][m];
 int k=l;auto q=a.p;if(rev)reverse(seq.begin(),seq.end());
 for(int i:seq)for(int j=beam.job[i].at;j<beam.job[i].to;j++)q[k++]=a.p[j];
 assert(price==fullCost(q)-a.cost&&feasible==validOrder(q));
 assert(abs(value*beam.unit-price*INV_B-tangent(a,q))<1.e-9);
 plans++;unitsChecked+=m;
}
static void inspectLarge(){
 for(int test=0;test<87;test++){
  int n=test<30?6+randomBits.range(30):test%5==0?500:50+randomBits.range(451);
  auto a=generateCase(n,test,false);State base=a;
  for(int i=0;i<31;i++)inspectBand(base);
  WindowPenalty w;for(int j=0;j<N;j++)w.multiplier[j]=4+randomBits.range(17);w.init(a);
  multiK=4;nShift=GAP;for(int k=0;k<4096;k++)coins[k]=-log((k+.5)/4096.);
  invK=stepK=5;nextK=30;weightR=.9;limitR=.5;pruneR=.7;extension=.0003;timeoutR=17;caution=.6;
  scal=.001+38*min(.01,a.invQG);prepareIncoming();tick=200;recent.count=0;
  for(int j=0;j<1100;j++){
   if(j%50==0){a=base;w.init(a);w.total=0;}
   int x=randomBits.range(N-1),z=x+1+randomBits.range(N-1-x);
   if(j%2)z=min(N-1,x+1+randomBits.range(9));
   int y=x+1+randomBits.range(z-x);
   Move m;
   if(j%5==0){if(!four(a,randomBits,m,4,6))continue;}
   else if(j%5==1&&x+1<z){m.type=1;m.a=x;m.c=z;deltaSwap(a,m);}
   else if(j%5==2){if(!quick(a,randomBits,m))continue;}
   else if(j%5==3){
    double carry=-1;
    if(!fan(a,randomBits,m,3600.,1.,0.,carry))continue;
   }else{m.a=x;m.b=y;m.c=z;deltaBlock(a,m);}
   inspectMove(a,w,m);
  }
  turns++;
 }
 printf("Move deltas %lld %lld %lld, feasible with slack %lld %lld %lld.\n",probed[0],probed[1],probed[2],relaxed[0],relaxed[1],relaxed[2]);
 printf("Chain checks %lld, deep %lld, accepted %lld. Band orders %lld, units %lld.\n",chains,depths,closed,plans,unitsChecked);
}
#ifndef USE_DRIVER
int main(){
 T_START=chrono::steady_clock::now();
 inspectSmall();inspectLarge();
 return 0;
}

#endif
