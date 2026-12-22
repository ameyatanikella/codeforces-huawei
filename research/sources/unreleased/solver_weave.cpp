// Relay: a single permutation walk with reversible transactions and an archive of prefix sets.
#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;
using I=long long;
using U=uint64_t;
constexpr int M=504;
static clock_t CPU_START;
static chrono::steady_clock::time_point T_START;
static double knob(const char*key,double fallback){
 auto ptr=getenv(key);return ptr?atof(ptr):fallback;
}
static double elapsed(){
 double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();
 double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;
 return max(wall,cpu);
}
static double budget;
static bool trace,check;
struct Random{
 U a=123456789;
 U bits(){ U x=(a+=0xa0761d6478bd642fULL);__uint128_t w=__uint128_t(x)*(x^0xe7037ed1a0b428dbULL);return U(w)^U(w>>64); }
 int pick(int n){return int((uint64_t(uint32_t(bits()))*n)>>32);}
 double uniform(){return ((bits()>>11)+.5)*0x1p-53;}
} dice;
struct Input {
 unsigned char data[65536];int at=0,end=0;
 int next(){
  if(at==end){at=0;end=int(fread(data,1,sizeof data,stdin));if(!end)return 0;}
  return data[at++];
 }
 I num(int places=0){
  int c=next();while(c&&c<33)c=next();
  I v=0;
  while(c>='0'&&c<='9'){v=v*10+c-'0';c=next();}
  if(c=='.'){
   c=next();
   while(c>='0'&&c<='9'){
    if(places>0){v=v*10+c-'0';--places;}
    c=next();
   }
  }
  while(places-->0)v*=10;
  return v;
 }
} input;
struct Task {
 int len,rate,lo,hi;
 vector<int> before,after;
 bitset<M> prev,next;
} job[M];
static int n,arcs;
static I base,cap;
static double fixedQ,mu,unit;
static uint32_t edge[M][M];
constexpr unsigned mask=(1u<<19)-1;
inline int benefit(unsigned w){return w&mask;}
inline int risk(unsigned w){return w>>19;}
inline double cash(unsigned w,double slope){return benefit(w)*slope-2.*risk(w);}
static double logScore(I g,I e,I cost){
 return 1e6*log(max(.000001,fixedQ+g))-2.*e-cost*mu;
}
static void load(){
 n=int(input.num());I init=input.num();cap=input.num();mu=1.e6/cap;
 for(int i=1;i<=n;i++){
  fixedQ+=input.num(3);auto&x=job[i];x.len=int(input.num());x.rate=int(input.num());
  base+=x.len*input.num()+init*x.rate;
 }
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)edge[i][j]=unsigned(input.num(3));
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)edge[i][j]+=unsigned(input.num(3))<<19;
 arcs=int(input.num());
 for(int k=0;k<arcs;k++){
  int i=int(input.num()),j=int(input.num());job[i].after.push_back(j);job[j].before.push_back(i);
 }
 int cnt[M]={},seq[M],tail=0;
 for(int i=1;i<=n;i++){
  auto&x=job[i];x.lo=input.num()-1;x.hi=input.num()-1;
  if(!(cnt[i]=int(x.before.size())))seq[tail++]=i;
 }
 for(int k=0;k<tail;k++){
  int a=seq[k];
  for(int b:job[a].after){
   job[b].prev|=job[a].prev;job[b].prev.set(a);
   if(!--cnt[b])seq[tail++]=b;
  }
 }
 for(int k=n;k-->0;){
  int a=seq[k];
  for(int b:job[a].after){job[a].next|=job[b].next;job[a].next.set(b);}
 }
 for(int pass=0;pass<2;pass++)for(int dir:{1,-1}){
  for(int k=0;k<n;k++){
   auto&x=job[seq[dir==1?k:n-1-k]];int list[M],u=0;
   const auto& closure=dir==1?x.prev:x.next;
   for(int j=1;j<=n;j++)if(closure[j])list[u++]=dir==1?job[j].lo:n-1-job[j].hi;
   sort(list,list+u);int t=0;
   for(int j=0;j<u;j++)t=max(t,list[j])+1;
   if(dir==1)x.lo=max(x.lo,t);else x.hi=min(x.hi,n-1-t);
  }
 }
}
struct Result{
 int p[M];double score=-1.e100;
 I bill=0,g=0,e=0;
 bool evaluate(const int*order,bool always=false){
  int loc[M];fill_n(loc,n+1,-1);
  I tok=0,c=base,b=0,r=0;int last=0;
  for(int k=0;k<n;k++){
   int u=order[k];if(u<1||u>n||loc[u]>=0)return false;
   auto&x=job[u];if(k<x.lo||k>x.hi)return false;
   for(int a:x.before)if(loc[a]<0)return false;
   loc[u]=k;unsigned w=edge[last][u];
   b+=benefit(w);r+=risk(w);last=u;c+=tok*x.rate;tok+=x.len;
  }
  if(!always&&c>cap)return false;
  double f=logScore(b,r,c);
  if(!always&&score>=f-1e-8)return false;
  copy_n(order,n,p);bill=c;g=b;e=r;score=f;return true;
 }
} answer,cheap;
static double points(double f){return 100*exp(f/1.e6)/max(1.,fixedQ+100000.*(n-1));}
// Every schedule respects remaining deadline capacity and precedence.
static bool construct(double slope,double loadPrice,double noise,int mode){
 int in[M],due[M]={},ready[M],out[M],nr=0,cur=0,limit=-1;
 double key[M]={};I debit[M]={};
 for(int a=1;a<=n;a++){
  auto&x=job[a];++due[x.hi];in[a]=int(x.before.size());
  if(!in[a])ready[nr++]=a;
  key[a]=double(x.rate)/max(1,x.len);
  if(!mode)for(int b=1;b<=n;b++)debit[a]+=max(0LL,I(x.len)*job[b].rate-I(x.rate)*job[b].len);
 }
 for(int k=0;k<n;k++){
  {
   int demand=0;limit=k;
   while(limit<n){demand+=due[limit];if(demand>=limit+1-k)break;++limit;}
  }
  int who=-1;double best=-1.e100;
  for(int t=0;t<nr;t++){
   int a=ready[t];auto&x=job[a];if(x.lo>k||x.hi>limit)continue;
   double pr=mode==1?key[a]:mode==2?-double(x.hi):cash(edge[cur][a],slope)-loadPrice*debit[a]*mu+noise*dice.uniform();
   if(pr>best){best=pr;who=t;}
  }
  if(who<0)return false;
  int v=out[k]=cur=ready[who];ready[who]=ready[--nr];--due[job[v].hi];
  for(int a:job[v].after)if(!--in[a])ready[nr++]=a;
  if(!mode)for(int a=1;a<=n;a++)debit[a]-=max(0LL,I(job[a].len)*job[v].rate-I(job[a].rate)*job[v].len);
 }
 Result test;if(!test.evaluate(out,true))return false;
 if(cheap.score<-1e90||test.bill<cheap.bill)cheap=test;
 if(test.bill<=cap&&test.score>answer.score)answer=test;
 return true;
}
static void seed(){
 double g=fixedQ;
 for(int a=1;a<=n;a++){
  int best=0;for(int b=1;b<=n;b++)best=max(best,benefit(edge[a][b]));
  g+=.8*best;
 }
 double slope=1e6/max(1.,g);unit=1000+38000*slope;
 construct(slope,0,0,2);construct(slope,0,0,1);
 for(double c:{.75,.15,2.,.04,6.,1.4,0.,24.,.5,80.,4.,1.e5}){
  if(elapsed()>.08*budget)break;
  construct(slope,c,.015*unit,0);
 }
}
// Small exact base case for tight budgets and arbitrary reward.
static void tiny(){
 int v[M],used[M]={};bool done=false;int calls=0;
 auto dfs=[&](auto&&self,int k,I c,I tok,I g,I r)->void{
  if(c>cap||done)return;
  if(!(++calls&8191)&&elapsed()>.9*budget)done=true;
  if(k==n){if(logScore(g,r,c)>answer.score)answer.evaluate(v);return;}
  for(int i=1;i<=n;i++)if(!used[i]&&job[i].hi<k)return;
  for(int i=1;i<=n;i++)if(!used[i]&&job[i].lo<=k){
   bool ok=true;for(int p:job[i].before)if(!used[p])ok=false;
   if(!ok)continue;
   used[i]=1;v[k]=i;unsigned w=k?edge[v[k-1]][i]:0;
   self(self,k+1,c+tok*job[i].rate,tok+job[i].len,g+benefit(w),r+risk(w));used[i]=0;
  }
 };
 dfs(dfs,0,base,0,0,0);
}
// Cut slots are numbered 0..n. Exchange [a,b) with [b,c).
struct Change{
 int a,b,c,dg,dr,violation;I cost;
};
struct Order {
 int id[M],pos[M],due[M],early[M],load[M],pref[M];
 I tokens[M],rates[M],bill,g,r;double slope;int debt;
 inline int left(int k)const{return k?id[k-1]:0;}
 void prices(){slope=1.e6/max(1.,fixedQ+g);}
 void sync(int i){
  int v=id[i];pos[v]=i;auto&x=job[v];
  early[i]=x.lo-i;due[i]=i-x.hi;
  tokens[i+1]=tokens[i]+x.len;rates[i+1]=rates[i]+x.rate;
  pref[i+1]=pref[i]+load[v]*max({0,early[i],due[i]});
 }
 void init(const Result&z){
  copy_n(z.p,n,id);id[n]=0;
  tokens[0]=rates[0]=pref[0]=0;fill_n(load,n+1,1);
  for(int k=0;k<n;k++)sync(k);
  bill=z.bill;g=z.g;r=z.e;debt=pref[n];prices();
 }
 inline Change make(int a,int b,int c)const{
  int x=left(a),y=left(b),z=left(c),u=id[a],v=id[b],w=id[c];
  unsigned prev=edge[x][u]+edge[y][v]+edge[z][w],cur=edge[x][v]+edge[z][u]+edge[y][w];
  I dc=(tokens[c]-tokens[b])*(rates[b]-rates[a])-(rates[c]-rates[b])*(tokens[b]-tokens[a]);
  return {a,b,c,benefit(cur)-benefit(prev),risk(cur)-risk(prev),0,dc};
 }
 inline double upper(const Change&h,double price)const{return h.dg*slope-2.*h.dr-price*h.cost;}
 inline double delta(const Change&h,double price)const{
  double x=h.dg*slope*1e-6;
  double gain=fabs(x)<.025?x*(1.-x*(.5-x*(1./3-x*.25))):log(max(.000001,fixedQ+g+h.dg)/max(.000001,fixedQ+g));
  return gain*1e6-h.dr*2.-h.cost*price;
 }
 bool precedes(const Change&h)const{
  if(!arcs)return true;
  int a=h.a,b=h.b,c=h.c;
  if(b-a<c-b){
   for(int i=a;i<b;i++)for(int v:job[id[i]].after)if(unsigned(pos[v]-b)<unsigned(c-b))return false;
  }else for(int i=b;i<c;i++)for(int v:job[id[i]].before)if(unsigned(pos[v]-a)<unsigned(b-a))return false;
  return true;
 }
 inline int refund(int a,int c)const{return debt?pref[c]-pref[a]:0;}
 inline bool assess(Change&h,int maxDist,double room,double fee)const{
  int acc=-refund(h.a,h.c);
  if(room<=fee*acc)return false;
  for(int step=0;step<2;step++){
   int i=step?h.b:h.a,end=step?h.c:h.b,shift=step?h.a-h.b:h.c-h.b;
   for(;i<end;i++){
    int d=max(early[i]-shift,due[i]+shift);
    if(d>0){
     if(d>maxDist)return false;
     acc+=d*load[id[i]];
     if(acc*fee>=room)return false;
    }
   }
  }
  h.violation=acc;return true;
 }
 void verify()const{
  I G=0,R=0,C=base,t=0,h=0;int D=0;
  for(int i=0;i<n;i++){
   int v=id[i];unsigned e=edge[left(i)][v];G+=benefit(e);R+=risk(e);
   if(pos[v]!=i||tokens[i]!=t||rates[i]!=h||pref[i]!=D)abort();
   for(int x:job[v].before)if(pos[x]>=i)abort();
   D+=max({0,job[v].lo-i,i-job[v].hi})*load[v];C+=t*job[v].rate;t+=job[v].len;h+=job[v].rate;
  }
  if(D!=debt||G!=g||R!=r||C!=bill||pref[n]!=D)abort();
 }
 inline void move(Change h){
  int a=h.a,l=h.b-a,d=h.c-h.b,buf[M];int*p=id+a;
  if(l<=d){memcpy(buf,p,4*l);memmove(p,p+l,d*4);memcpy(p+d,buf,l*4);}
  else{memcpy(buf,p+l,d*4);memmove(p+d,p,l*4);memcpy(p,buf,d*4);}
  for(int i=a;i<h.c;i++)sync(i);
  if(h.violation)for(int j=h.c+1;j<=n;j++)pref[j]+=h.violation;
  debt+=h.violation;g+=h.dg;r+=h.dr;bill+=h.cost;prices();
  if(check)verify();
 }
 void undo(Change h){
  move({h.a,h.a+(h.c-h.b),h.c,-h.dg,-h.dr,-h.violation,-h.cost});
 }
 inline void record(){
  if(!debt&&bill<=cap&&logScore(g,r,bill)>answer.score+1e-7)answer.evaluate(id);
 }
} route;

// Find the minimum-bill extension for a small tight instance. Once the
// scheduled set is known its token count is independent of its order.
static bool minBill(){
 if(n>20||answer.score>-1e90)return false;
 int size=1<<n,need[M]={};
 vector<I> dp(size,cap+1),tok(size);vector<unsigned char> last(size);
 for(int i=1;i<=n;i++)for(int p:job[i].before)need[i]|=1<<(p-1);
 dp[0]=base;
 for(int S=0;S<size;S++){
  if(dp[S]>cap)continue;
  int k=__builtin_popcount(unsigned(S));
  for(int rem=(size-1)^S;rem;rem&=rem-1){
   int j=__builtin_ctz(rem)+1;
   auto&x=job[j];
   if(k<x.lo||k>x.hi||(need[j]&~S))continue;
   int T=S|(1<<(j-1));
   I cost=dp[S]+tok[S]*x.rate;
   if(cost<dp[T]){dp[T]=cost;tok[T]=tok[S]+x.len;last[T]=j;}
  }
 }
 if(dp.back()>cap)return false;
 int out[M],s=size-1;
 for(int k=n;k-->0;){out[k]=last[s];s^=1<<(out[k]-1);}
 return answer.evaluate(out);
}

static void rescueBudget(){
 if(minBill())return;
 if(answer.score>-1e90||cheap.score<-1e90)return;
 route.init(cheap);
 double stop=budget*.96;
 for(int it=0;elapsed()<stop;it++){
  double best=0;Change chosen{};
  for(int k=0;k<5000;k++){
   int a=dice.pick(n-1),c=a+2+dice.pick(n-1-a);
   if(dice.bits()&1)c=min(n,a+2+dice.pick(16));
   int b=(dice.bits()&1)?a+1:c-1;
   auto h=route.make(a,b,c);
   double f=double(h.cost)-double(cap)*.00005*dice.uniform();
   if(f>=best||!route.assess(h,0,1,0)||!route.precedes(h))continue;
   best=f;chosen=h;
  }
  if(chosen.b)route.move(chosen);
  else route.init(cheap);
  if(route.bill<=cap){route.record();break;}
  if(route.bill<cheap.bill)cheap.evaluate(route.id,true);
  if(it%30==29)route.init(cheap);
 }
}
constexpr int L=24;
struct List {
 int cnt=0,v[L]={};float weight[L]={};
 inline void add(int x,float f,int lim=L){
  int j=cnt;
  if(j>=lim){if(weight[lim-1]>=f)return;j=lim-1;}else ++cnt;
  while(j&&weight[j-1]<f){v[j]=v[j-1];weight[j]=weight[j-1];--j;}
  v[j]=x;weight[j]=f;
 }
};
struct Menu {
 List out[M],in[M],choice[M],enter[M];
 double value[M][M],ask[M],pay[M];
 int strong[M],where[M],last[M][16]={},hist=0;
 void prepare(){
  double w0=route.slope;
  for(int u=1;u<=n;u++)for(int v=1;v<=n;v++){
   auto &x=job[u],&y=job[v];
   bool valid=u!=v&&!x.prev[v]&&max(x.lo+1,y.lo)<=min(x.hi+1,y.hi)&&(x.next&y.prev).none();
   value[u][v]=valid?cash(edge[u][v],w0):-1.e20;
  }
  for(int t=0;t<6;t++){
   for(int i=1;i<=n;i++){
    double a=-1.e10,b=a;
    for(int j=1;j<=n;j++){
     double f=t%2?value[j][i]-ask[j]:value[i][j]-pay[j];
     if(f>a)b=a,a=f;else b=max(f,b);
    }
    if(a<-1.e8)a=0;
    if(b<-1.e8)b=a;
    double &z=t%2?pay[i]:ask[i];z=.5*z+.26*b+.24*a;
   }
  }
  for(int u=1;u<=n;u++)for(int v=1;v<=n;v++)if(value[u][v]>-1.e10){
   out[u].add(v,value[u][v]-.76*pay[v]);
   in[v].add(u,value[u][v]-.76*ask[u],12);
  }
  for(int u=1;u<=n;u++){choice[u]=out[u];enter[u]=in[u];}
 }
 void sample(){
  for(int i=0;i<n;i++)last[route.id[i]][hist&15]=route.id[i+1];
  ++hist;
 }
 int backward[M],forward[M],weak[M],nweak=0;
 void pack(){
  nweak=0;
  for(int i=0;i<n;i++){
   int u=route.id[i],v=route.id[i+1],h=0;
   if(hist>=4)for(int j=0;j<min(hist,16);j++)h+=last[u][j]==v;
   strong[u]=h;
   double f=cash(edge[u][v],route.slope)-ask[u]-pay[v];
   if(v&&f<-.10*unit&&h<=9)weak[nweak++]=u;
  }
  auto tight=[&](int u,int v){
   return strong[u]>=11||(out[u].cnt&&out[u].v[0]==v&&in[v].v[0]==u&&strong[u]>=3);
  };
  for(int i=0;i<n;i++){
   int u=route.id[i],v=route.left(i);
   backward[u]=i&&tight(v,u)?min(14,backward[v]+1):1;
  }
  for(int i=n;i-->0;){
   int u=route.id[i],v=route.id[i+1];
   forward[u]=v&&tight(u,v)?min(14,forward[v]+1):1;
  }
 }
 void update(int u){
  auto &a=choice[u];a.cnt=0;
  int i=route.pos[u];
  auto &row=out[u];
  for(int k=0;k<row.cnt;k++){
   int v=row.v[k],j=route.pos[v],old=route.left(j);
   int l=min(i,j)+1,r=max(i,j);I x=route.tokens[r]-route.tokens[l],y=route.rates[r]-route.rates[l];
   double sign=i<j?mu:-mu;
   double ca=(x*job[u].rate-y*job[u].len)*sign,cb=(y*job[v].len-x*job[v].rate)*sign;
   int da=max({0,job[u].lo-j+int(i<j),j-int(i<j)-job[u].hi});
   int db=max({0,job[v].lo-i-int(i<j),i+int(i<j)-job[v].hi});
   double wa=.55*ca+unit*min(1.35,.12*da),wb=.55*cb+unit*min(1.35,.12*db);
   double opportunity=old?cash(edge[old][v],route.slope)-ask[old]:0.;
   double f=cash(edge[u][v],route.slope)-.48*opportunity-.40*pay[v]-min(wa,wb);
   f+=unit*(.40*(k==0)-.11*strong[old]/16.-.41*abs(i-j)/n-.63*(i+1==j));
   a.add(v+((wb<wa?2:1)<<10),f);
  }
 }
} menu;
// One draw pays for every cut in a transaction, including temporary losses.
struct Walk {
 double price,fee,temperature,exponential[4096];
 int depth,dist,trials;
 long long attempts=0,closed=0,nested=0,iterations=0;
 I seen[18];int path[18];
 double window(const Change&h)const{return route.refund(h.a,h.c)*fee;}
 int weak(const Change&h)const{
  int found=-1;double worst=1.e30;
  for(int p:{h.a,h.a+h.c-h.b,h.c})if(p&&p<n){
   int a=route.id[p-1],b=route.id[p];double f=cash(edge[a][b],route.slope);
   if(f<worst)worst=f,found=p;
  }
  return found;
 }
 double loss(int i,int j)const{
  int a=route.left(i),b=route.id[j];
  return a&&b?menu.ask[a]+menu.pay[b]-cash(edge[a][b],route.slope):0.;
 }
 bool follow(Change h,double room,int level){
  seen[level]=route.bill;path[level]=route.g;
  route.move(h);
  int pivot=weak(h);
  double high=-2.3*temperature,free=0;Change more{};
  if(pivot>0){
   auto &o=menu.choice[route.id[pivot-1]],&e=menu.enter[route.id[pivot]];
   int no=min(5,o.cnt),ne=min(5,e.cnt);
   for(int t=0;t<trials&&ne+no;t++){
    bool forward=t%2==0;
    int m=forward?no:ne;if(!m)continue;
    int rank=(t/2)%m,d=1+t/(2*m);
    int i=forward?pivot:route.pos[e.v[rank]]+1;
    int j=forward?route.pos[o.v[rank]&1023]:pivot;
    if(i==j||i==j+1)continue;
    for(int s=0;s<2;s++){
     int k=s?j+d:i-d;
     if(i<j){if(k<0||k>n)continue;}else if(k<=j||k>=i)continue;
     int a=min(i,k),c=max(j,k);
     if(i>j)a=j,c=i;
     int b=i+j+k-a-c;
     if(a==h.a&&c==h.c&&b==a+c-h.b)continue;
     Change z=route.make(a,b,c);
     double top=room+route.upper(z,price);
     double floor=level?min(0.,high-.8*unit):0.;
     if(top+window(z)<=floor||!route.assess(z,dist,top-floor,fee))continue;
     double rem=room+route.delta(z,price)-fee*z.violation;
     if(rem<=floor)continue;
     bool loop=false;
     for(int r=level;r<=depth;r++)if(seen[r]==route.bill+z.cost&&path[r]==route.g+z.dg){loop=true;break;}
     if(loop)continue;
     if(rem>0){
      if(!route.precedes(z))continue;
      route.move(z);nested+=level<depth;return true;
     }
     if(level){
      double opt=rem+min(.8*unit,.92*max({loss(a,b),loss(b,c),loss(c,a)}));
      if(opt>high&&route.precedes(z)){high=opt;more=z;free=rem;}
     }
    }
   }
  }
  if(more.b&&follow(more,free,level-1))return true;
  route.undo(h);return false;
 }
 double swaps;int exchangeK;
 // Interchange the outer pieces in [a,b),[b,c),[c,d).
 bool exchange(){
  int u=menu.nweak&&dice.pick(4)==0?menu.weak[dice.pick(menu.nweak)]:1+dice.pick(n);
  auto &row=menu.choice[u];if(!row.cnt)return false;
  int i=route.pos[u]+1,j=route.pos[row.v[dice.pick(1+dice.pick(min(11,row.cnt)))]&1023];
  if(i>j)swap(i,j);
  if(j-i<2)return false;
  auto arc=[&](int x,int y){return edge[route.left(x)][route.id[y]];};
  double coin=temperature*exponential[dice.bits()&4095];
  auto raw=arc(i,j)+arc(j,i),old=arc(i,i)+arc(j,j);
  bool dir=dice.bits()&1;
  for(int t=0;t<exchangeK;t++){
   int len=1+dice.pick(min(6,j-i-1)),len2=(dice.bits()&1)?len:1+dice.pick(5);
   int a=i-(dir?len:0),b=a+len,c=j-(dir?len2:0),d=c+len2;
   dir=!dir;
   if(a<0||b>=c||d>n)continue;
   int x=dir?b:a,y=dir?d:c;
   auto add=raw+arc(x,y)+arc(y,x),rem=old+arc(x,x)+arc(y,y);
   I dc=(route.tokens[d]-route.tokens[b])*(route.rates[c]-route.rates[a])-(route.tokens[c]-route.tokens[a])*(route.rates[d]-route.rates[b]);
   Change h={a,b,d,benefit(add)-benefit(rem),risk(add)-risk(rem),0,dc};
   int penalty=-route.refund(a,d);
   if(coin+route.upper(h,price)<=fee*penalty)continue;
   double room=coin+route.delta(h,price);
   auto shift=[&](int l,int r,int step){
    if(!step){penalty+=route.refund(l,r);return true;}
    for(int k=l;k<r;k++){
     int z=max(route.early[k]-step,route.due[k]+step);
     if(z>0){
      penalty+=route.load[route.id[k]]*z;
      if(z>dist||penalty*fee>=room)return false;
     }
    }
    return true;
   };
   if(!shift(a,b,d-b)||!shift(c,d,a-c)||!shift(b,c,len2-len)||room<=penalty*fee)continue;
   bool legal=true;
   for(int z=a;z<b;z++)for(int v:job[route.id[z]].after)if(route.pos[v]<d&&route.pos[v]>=b)legal=false;
   for(int z=c;z<d;z++)for(int v:job[route.id[z]].before)if(route.pos[v]>=b&&route.pos[v]<c)legal=false;
   if(!legal)continue;
   int tmp[M],*q=route.id;
   copy(q+a,q+b,tmp);copy(q+c,q+d,tmp+len);
   memmove(q+a+len2,q+b,(c-b)*sizeof(int));
   copy(tmp,tmp+len,q+d-len);copy(tmp+len,tmp+len+len2,q+a);
   for(int k=a;k<d;k++)route.sync(k);
   for(int k=d+1;k<=n;k++)route.pref[k]+=penalty;
   route.bill+=dc;route.r+=h.dr;route.g+=h.dg;route.debt+=penalty;route.prices();
   if(check)route.verify();
   swaps++;return true;
  }
  return false;
 }
 double gumbel[16384],noise;int jumps=0;
 // Draw the best insertion among every legal gap with an additive random utility.
 int cadence=0,spanCap=0,merged=0,accepted=0,large=0;
 double perturb=0;
 // Solve the interleaving of two subsequences. The DP state only needs
 // the two prefix lengths and the identity of the last list touched.
 bool weave(){
  int len=min(n,spanCap/2+dice.pick(spanCap/2+1)),lo=dice.pick(n-len+1);
  int a=-1,b=-1;
  if(dice.pick(5)){
   for(int t=0;t<6;t++){
    int u=t<2&&menu.nweak?menu.weak[dice.pick(menu.nweak)]:1+dice.pick(n);
    auto &q=menu.choice[u];if(!q.cnt)continue;
    int i=route.pos[u],j=route.pos[q.v[dice.pick(min(6,q.cnt))]&1023];
    if(i+1>=j||j-i>=len)continue;
    a=i;b=j;int l=max(0,b-len+1),r=min(a,n-len);
    lo=l+dice.pick(r-l+1);break;
   }
  }
  const int hi=lo+len,first=route.left(lo),last=route.id[hi];
  int p[2][M],index[M],cnt[2]={},need[2][M]={};
  I tok[2][M];int side[M];double stay[2][M];
  for(int h=0;h<2;h++){p[h][0]=first;tok[h][0]=0;}
  int s=0,threshold=6+dice.pick(20);
  for(int k=lo;k<hi;k++){
   if(k!=lo){
    int u=route.left(k);
    int gate=menu.strong[u]>9?threshold/3:threshold;
    if(dice.pick(32)<gate)s^=1;
   }
   if(a>=0&&k>=a&&k<=b)s=k!=a&&k!=b;
   int x=route.id[k];side[x]=s;
   int j=index[x]=++cnt[s];p[s][j]=x;
   tok[s][j]=tok[s][j-1]+job[x].len;
   stay[s][j]=cash(edge[p[s][j-1]][x],route.slope);
  }
  int A=cnt[0],B=cnt[1];if(!A||!B)return false;
  if(arcs)for(int h=0;h<2;h++)for(int k=1;k<=cnt[h];k++){
   for(int u:job[p[h][k]].before)if(route.pos[u]>=lo&&side[u]!=h)
    need[h][k]=max(need[h][k],index[u]);
  }
  ++merged;
  double jitter=temperature*perturb*dice.uniform();
  constexpr double bad=-1.e40;
  double endA[M],endB[M];static unsigned char prev[M][M];
  for(int i=0;i<=A;i++){
   int x=p[0][i];double r0=job[x].rate*price;
   for(int j=0;j<=B;j++){
    if(i+j==0){endA[0]=endB[0]=0;continue;}
    int y=p[1][j],k=lo+i+j-1;
    I total=tok[0][i]+tok[1][j];double m=bad,w=bad;int pre=0;
    if(i&&j>=need[0][i]){
     int viol=max({0,job[x].lo-k,k-job[x].hi});
     if(viol<=dist){
      double a=endA[j]+stay[0][i],b=endB[j]+cash(edge[y][x],route.slope);
      pre=b>a;
      m=max(a,b)-(total-job[x].len)*r0-viol*fee*route.load[x];
     }
    }
    if(j&&i>=need[1][j]){
     int viol=max({0,job[y].lo-k,k-job[y].hi});
     if(viol<=dist){
      double a=endA[j-1]+cash(edge[x][y],route.slope),b=endB[j-1]+stay[1][j];
      pre|=(b>a)<<1;
      w=max(a,b)-(total-job[y].len)*price*job[y].rate-viol*fee*route.load[y];
     }
    }
    U bits=dice.bits();endA[j]=m+jitter*gumbel[bits&16383];endB[j]=w+jitter*gumbel[(bits>>16)&16383];
    prev[i][j]=pre;
   }
  }
  double o=endA[B]+cash(edge[p[0][A]][last],route.slope);
  double v=endB[B]+cash(edge[p[1][B]][last],route.slope);
  if(max(o,v)<-1e30)return false;
  int seq[M],changed=0;s=v>o;
  for(int k=hi;k-->lo;){
   int h=(prev[cnt[0]][cnt[1]]>>s)&1;
   seq[k]=p[s][cnt[s]--];s=h;
   changed+=seq[k]!=route.id[k];
  }
  if(!changed)return false;
  Change h{};int u=first;I diff=0;h.violation=-route.refund(lo,hi);
  for(int k=lo;k<=hi;k++){
   int x=k==hi?last:seq[k];
   unsigned a=edge[u][x],b=edge[route.left(k)][route.id[k]];
   h.dg+=benefit(a)-benefit(b);h.dr+=risk(a)-risk(b);
   if(k==hi)break;
   h.cost+=diff*job[x].rate-(route.tokens[k]-route.tokens[lo])*job[route.id[k]].rate;
   diff+=job[x].len;u=x;h.violation+=max({0,job[x].lo-k,k-job[x].hi})*route.load[x];
  }
  if(route.delta(h,price)-fee*h.violation+temperature*exponential[dice.bits()&4095]<0)return false;
  for(int k=lo;k<hi;k++){route.id[k]=seq[k];route.sync(k);}
  if(h.violation)for(int k=hi+1;k<=n;k++)route.pref[k]+=h.violation;
  route.debt+=h.violation;route.bill+=h.cost;route.g+=h.dg;route.r+=h.dr;route.prices();
  if(check)route.verify();
  ++accepted;large+=changed>=12;return true;
 }
 bool reposition(){
  int a=dice.pick(n);
  if(menu.nweak&&dice.pick(3)==0)a=route.pos[menu.weak[dice.pick(menu.nweak)]];
  int len=min(n-a,(dice.bits()&1)?menu.forward[route.id[a]]:1+dice.pick(6));
  int b=a+len,lower=0,upper=n;
  for(int k=a;k<b;k++){
   auto&u=job[route.id[k]];
   lower=max(lower,u.lo-(k-a)-dist);upper=min(upper,u.hi+(b-k)+dist);
   for(int v:u.before)if(route.pos[v]<a)lower=max(lower,route.pos[v]+1);
   for(int v:u.after)if(route.pos[v]>=b)upper=min(upper,route.pos[v]);
  }
  double sigma=temperature*noise,high=sigma*gumbel[dice.bits()&16383];
  int x=route.left(a),y=route.id[a],z=route.left(b),v=route.id[b];
  unsigned cut=edge[x][y]+edge[z][v],joined=edge[x][v];
  I O=route.tokens[b]-route.tokens[a],P=route.rates[b]-route.rates[a];
  Change chosen{};
  for(int j=lower;j<=upper;j++){
   if(j>=a&&j<=b)continue;
   int l=route.left(j),r=route.id[j];
   auto from=cut+edge[l][r],to=joined+edge[l][y]+edge[z][r];
   Change h={min(j,a),j<a?a:b,max(b,j),benefit(to)-benefit(from),risk(to)-risk(from),0,(route.tokens[j]-route.tokens[a])*P-(route.rates[j]-route.rates[a])*O};
   double t=sigma*gumbel[dice.bits()&16383];
   double score=t+route.upper(h,price);
   if(score+window(h)<=high||!route.assess(h,dist,score-high,fee))continue;
   double real=t+route.delta(h,price)-h.violation*fee;
   if(real>high){chosen=h;high=real;}
  }
  if(!chosen.b)return false;
  route.move(chosen);++jumps;return true;
 }
 int fan;
 bool sample(int i,int j,bool right,int k){
  int lo=i>j?j+1:right?j+1:0,hi=i>j?i-1:right?n:i-1;
  if(hi<lo)return false;
  U draw=dice.bits();
  for(int t=0;t<4;t++){
   if(k<lo||k>hi)break;
   int a=min({k,i,j}),c=max({k,i,j}),b=i+j+k-a-c;
   Change h=route.make(a,b,c);
   double coin=temperature*exponential[draw&4095];
   double room=coin+route.upper(h,price);
   if(room+window(h)>0&&route.assess(h,dist,room,fee)&&route.precedes(h)&&coin+route.delta(h,price)>fee*h.violation){
    route.move(h);return true;
   }
   k+=right?1:-1;draw>>=12;
  }
  return false;
 }
 bool propose(double progress){
  U x=dice.bits();
  int a=int((uint64_t(uint32_t(x))*n)>>32)+1;
  if(((x>>56)&7)==0&&menu.nweak)a=menu.weak[dice.pick(menu.nweak)];
  int i=route.pos[a]+1,j,d=1+int((x&65535)*6>>16);bool right=(x>>49)&1;
  auto&row=menu.choice[a];
  if((x>>60)==15||!row.cnt){
   j=dice.pick(n);
  }else{
   int enc;
   if((x>>60)<4&&menu.hist>=4){
    enc=menu.last[a][dice.pick(min(16,menu.hist))];
    if(!enc)return false;
   }else{
    int m=min(row.cnt,arcs*4<n?7:13);
    int y=(x>>32)&255,z=(x>>40)&255;
    int rank=((1+((y*m)>>8))*z)>>8;
    enc=row.v[rank];
   }
   j=route.pos[enc&1023];
   if(enc>1023&&((x>>51)&3))right=enc>>11;
   if(((x>>53)&7)<5)d=right?menu.forward[route.id[j]]:menu.backward[a];
  }
  if(i==j||i==j+1)return false;
  int v=route.id[j],u=right?v:a,at=right?i-int(i>j):j-int(i<j);
  if(at+dist<job[u].lo||at>job[u].hi+dist)return false;
  int k=right?j+d:i-d;
  if(i>j)k=clamp(k,j+1,i-1);else k=clamp(k,0,n);
  if(int(x>>8&15)<fan)return sample(i,j,right,k);
  int l=i>j?j:min(k,i),r=i>j?i:max(k,j),mid=i+j+k-l-r;
  Change h=route.make(l,mid,r);
  double coin=temperature*exponential[dice.bits()&4095];
  double val=route.upper(h,price);
  double room=val+coin;
  bool repair=room+window(h)<=0;
  if(repair){
   if(progress<.016||trials==0)return false;
   double credit=coin*(2.45+4.45*progress*progress);
   if(val+credit<0){
    if(!depth||!(x&131072)||val+credit<-1.3*unit)return false;
    if(val+credit+.78*max({loss(l,mid),loss(mid,r),loss(r,l)})<=0)return false;
   }
   if(!route.precedes(h)||!route.assess(h,dist,1.e40,fee))return false;
   ++attempts;
   if(follow(h,coin+route.delta(h,price)-h.violation*fee,depth)){++closed;return true;}
   return false;
  }
  if(!route.assess(h,dist,room,fee)||!route.precedes(h))return false;
  if(coin+route.delta(h,price)<=h.violation*fee)return false;
  route.move(h);return true;
 }
 void run(double stop);
} walk;

struct Archive{
 static constexpr int S=10000,A=24000,B=4096,H=32768;
 struct Vertex{U hash;int sum,head;I tokens;};
 struct Label{double value;short last,next;};
 struct Step{short prev,x,y;};
 struct Layer{
  int count,labels;short table[H],first[3][B],next[3][S];
  Vertex cells[S];Label states[A];
  void clear(){
   count=labels=0;memset(table,0,sizeof table);memset(first,0,sizeof first);
  }
  static int bucket(U h,int j){return (h>>(j*12))&(B-1);}
  int get(U h,int sum){
   unsigned slot=(h*0x9e3779b97f4a7c15ULL)>>49;
   while(table[slot]){
    int q=table[slot];if(cells[q].hash==h)return q;
    slot=(slot+1)&(H-1);
   }
   int q=table[slot]=++count;
   cells[q]={h,sum,-1,0};
   for(int j=0;j<3;j++){
    auto &v=first[j][bucket(h,j)];next[j][q]=v;v=q;
   }
   return q;
  }
 } layer[3];
 Step path[M][A];
 struct Path{U key;int sum,latest;};
 Path active[S];
 unsigned short keyAt[M][S],due[M][S];
 int count=0,limit=clamp(int(knob("SAVES",3100)),0,5400);
 double next=knob("BEGIN",.27),step=(.986-next)/max(limit,1);
 U mapLog[M][4096],prior[M];
 int counts[M],period=knob("STORE",1024);
 double begin=knob("SPAN",.48);
 void capture(){
  U h=0;
  for(int k=0;k<n;k++){
   h^=tag[route.id[k]];
   if(prior[k]!=h){
    prior[k]=h;mapLog[k][counts[k]++&4095]=h;
   }
  }
 }
 U tag[M];int checkpoints=0,returns=0;
 void init(){
  Random r;r.a=137391;
  for(int u=1;u<=n;u++){
   U noise=r.bits();
   U omitted=U(4095)<<(12*(u%3));
   tag[u]=(U(u)<<55)|(noise&((1ULL<<55)-1)&~omitted);
  }
 }
 void save(int j,const int*p){
  int end=n;
  for(int k=n-1;k>=0;k--){
   int a=p[k];keyAt[k][j]=a;due[k][j]=end;end=min(end,job[a].hi);
  }
 }
 void push(double f){
  if(count<limit&&f>=next){save(count++,route.id);next+=step;}
 }
 long long hits=0,two=0,steps=0;
 void solve(double stop,int length=0){
  if(count==0||elapsed()>=stop)return;
  double t0=elapsed();init();save(count,answer.p);
  int first=max(0,count-(length?length:count));
  int num=count+1;fill(active+first,active+num,Path{0,0,-1});
  auto &root=layer[0];root.clear();root.get(0,0);root.cells[1].head=0;
  root.states[0]={0,0,-1};root.labels=1;
  double rate=1.e6/max(1.,fixedQ+answer.g);
  double ref=0,high=1e-6;I tok=0;int last=0,at=-1;
  double baseline=answer.score;
  int level=0;
  for(int k=1;k<=n;k++){
   if((k&7)==1&&elapsed()>=stop)break;
   level=k;
   auto&to=layer[k%3];to.clear();
   int target=0;
   if(!length&&period)for(int j=0;j<min(4096,counts[k-1]);j++)to.get(mapLog[k-1][j],0);
   for(int i=first;i<num;i++){
    int a=keyAt[k-1][i];auto&h=active[i];h.key^=tag[a];h.sum+=a;
    h.latest=max(h.latest,job[a].lo);
    if(h.latest>=k||due[k-1][i]<k)continue;
    target=to.get(h.key,h.sum);
   }
   {
    constexpr int skip=1;
    auto&src=layer[(k-skip)%3];
    for(int i=1;i<=src.count;i++){
     auto&old=src.cells[i];if(old.head<0)continue;
     auto visit=[&](int q,int x,int y){
      int a=k-skip;
      if(a<job[x].lo||a>job[x].hi)return;
      if(y&&(k-1<job[y].lo||k-1>job[y].hi||job[x].prev[y]))return;
      double best=-1.e100;int from=-1;
      for(int s=old.head;s>=0;s=src.states[s].next){
       auto&w=src.states[s];double e=w.value+cash(edge[w.last][x],rate);
       if(e>best){best=e;from=s;}
      }
      I tokens=old.tokens+job[x].len;
      best-=old.tokens*job[x].rate*mu;
      if(y){best+=cash(edge[x][y],rate)-tokens*job[y].rate*mu;tokens+=job[y].len;two++;}
      ++hits;
      int v=y?y:x;auto&dest=to.cells[q];dest.tokens=tokens;
      int z=dest.head;while(z!=-1&&to.states[z].last!=v)z=to.states[z].next;
      if(z<0){
       if(to.labels>=A)return;
       z=to.labels++;to.states[z]={(double)-1e110,(short)v,(short)dest.head};dest.head=z;
      }
      if(best>to.states[z].value){
       to.states[z].value=best;path[k][z]={(short)from,(short)x,(short)y};
      }
     };
     for(int j=0;j<3;j++){
      int b=Layer::bucket(old.hash,j);
      for(int q=to.first[j][b];q;q=to.next[j][q]){
       auto&v=to.cells[q];U h=old.hash^v.hash;
       int x=h>>55;
       if(x>0&&x<=n&&x%3==j&&tag[x]==h)visit(q,x,0);
      }
     }
    }
   }
   steps+=to.labels;
   int u=answer.p[k-1],w=k<n?answer.p[k]:0;
   ref+=cash(edge[k>1?answer.p[k-2]:0][u],rate)-tok*job[u].rate*mu;tok+=job[u].len;
   for(int i=to.cells[target].head;i>=0;i=to.states[i].next){
    auto&z=to.states[i];
    double improvement=z.value-ref+cash(edge[z.last][w],rate)-cash(edge[u][w],rate);
    if(improvement>high){high=improvement;last=i;at=k;}
   }
  }
  if(at>0){
   int seq[M];copy_n(answer.p,n,seq);int k=at;
   while(k>0){auto x=path[k][last];last=x.prev;if(x.y)seq[--k]=x.y;seq[--k]=x.x;}
   answer.evaluate(seq);
  }
  if(trace)fprintf(stderr,"level %d %s %.5f samples %d reached %lld pairs %lld labels %lld improvement %.9f\n",level,length?"part":"dp",elapsed()-t0,count,hits,two,steps,points(answer.score)-points(baseline));
 }
 // Earliest still-available index, subject to the first saturated deadline.
 // The order already respects every dependency. A nonready vertex has
 // an earlier predecessor with an earlier release and a tighter deadline.
 int projects=0,legalized=0;
 void project(bool rev,bool inject){
  if(!route.debt)return;
  ++projects;
  int p[M],deadline[M],due[M]={},release[M],head[M],link[M];
  U alive[8]={};
  fill_n(head,n,-1);
  for(int k=0;k<n;k++){
   auto &x=job[route.id[rev?n-k-1:k]];
   release[k]=rev?n-1-x.hi:x.lo;deadline[k]=rev?n-1-x.lo:x.hi;
   ++due[deadline[k]];link[k]=head[release[k]];head[release[k]]=k;
  }
  // Maintain the tightest possible cut incrementally. Removing a job
  // with deadline d decreases the slack only for cuts strictly before d.
  int slack[M],total=0,cut=n;
  for(int i=0;i<n;i++){total+=due[i];slack[i]=i+1-total;if(!slack[i])cut=min(cut,i);}
  for(int k=0;k<n;k++){
   for(int a=head[k];a>=0;a=link[a])alive[a/64]|=U(1)<<(a%64);
   if(cut<k){cut=k;while(cut<n&&slack[cut])++cut;}
   int v=-1;
   for(int b=0;b*64<n&&v<0;b++){
    U z=alive[b];while(z){
     int w=b*64+__builtin_ctzll(z);
     if(deadline[w]<=cut){v=w;break;}
     z&=z-1;
    }
   }
   if(v<0||deadline[v]<k)return;
   alive[v/64]&=~(U(1)<<(v%64));
   p[rev?n-k-1:k]=route.id[rev?n-v-1:v];
   for(int j=k+1;j<deadline[v];j++)if(!--slack[j])cut=min(j,cut);
  }
  Result q;
  if(!q.evaluate(p))return;
  ++legalized;
  if(q.score>answer.score)answer=q;
  if(inject&&count<limit){save(count++,p);next+=step;}
 }
 void checkpoint(double stop,double price,double charge,int length,int policy){
  double f=answer.score;
  solve(stop,length);++checkpoints;
  double available=answer.score-logScore(route.g,route.r,route.bill)+(route.bill-answer.bill)*(price-mu)+route.debt*charge;
  if(available>0&&(policy==2||answer.score>f+1e-5)){
   route.init(answer);++returns;
  }
 }
} library;
void Walk::run(double stop){
 for(int i=0;i<4096;i++)exponential[i]=-log((i+.5)/4096.);
 cadence=knob("CADENCE",2048);spanCap=clamp(int(knob("SPANMAX",96)),12,500);perturb=knob("PERTURB",.45);
 int jumpsEvery=knob("ALLGAP",256);fan=knob("FAN",7);noise=knob("NOISE",1.);
 for(int i=0;i<16384;i++)gumbel[i]=-log(-log((i+.5)/16384.));
 int how=knob("PROJ",2),gap=knob("EVERY",65536);
 int cross=knob("X",7);exchangeK=knob("XK",2);
 int epochs=knob("EPOCH",4),policy=knob("POLICY",1),batch=knob("BATCH",700);
 double next=knob("FIRST",.64),jump=(.99-next)/max(epochs,1);
 trials=knob("TRIES",15);
 int maxDepth=clamp(int(knob("DEPTH",7)),0,14);
 double rate0=knob("RATE",.047),cool=knob("COOL",.048),on=knob("DEEP",.355);
 double start=elapsed(),span=max(.00001,stop-start),factor=.38;
 int prev[M]={},pass=0,shift=0;
 bitset<M> used[M];double novel=1.,change=1.,penalty=1.;
 int valid=0,idx=0;depth=0;
 library.init();menu.sample();menu.pack();
 double bias=max(0.,min(3.,(route.bill*mu/1e6-.87)*6.))+knob("BRAKE",.35);
 for(int u=1;u<=n;u++)menu.update(u);
 double wave=knob("WAVE",0),quench=knob("QUENCH",0),period=knob("PERIOD",.083),nextPhase=.14,offset=0;
 while(true){
  double f=(elapsed()-start)/span;
  if(f>=nextPhase){
   nextPhase+=period;offset=f>.83?0:wave*(offset>0?-.33:1.);
  }
  if(f>=1)break;
  if((iterations&8191)==0){
   if(iterations){
    int edits=0,news=0,travel=0;
    for(int k=0;k<n;k++){
     int u=route.id[k],v=route.id[k+1];edits+=prev[u]!=v;news+=!used[u][v];
     travel+=min(12,abs(k-menu.where[u]));
     menu.where[u]=k;prev[u]=v;used[u].set(v);
    }
    novel+=.17*(news/(edits+.03*n)-novel);
    if(f>.18&&novel<.06)on=min(f,on);
    double goal=rate0*pow(cool,f*(1.1-.1*f));
    double total=n*(1-exp(-1.4*goal*8192/n));
    double adj=exp(.47*clamp(travel/(9.*edits+.27*n)-(1.2-.42*f),-.6,.6));
    change+=.27*(edits*adj/(total+.1)-change);
    double ratio=.88*change+.12*pass/(8192*goal);
    factor=clamp(factor*exp(clamp(-.052*log(.02+ratio),-.06,.06)),.012,.64);
    penalty=clamp(penalty*exp(.105*(.012-valid/32.)),.04,5.);
    valid=pass=0;
   }
   if((iterations&65535)==0){
    menu.sample();
    for(int k=0;k<n;k++){
     int&x=route.load[route.id[k]];
     x=clamp(x+(max(route.early[k],route.due[k])>0?1:-1),1,5);
     route.sync(k);
    }
    route.debt=route.pref[n];
   }
   menu.pack();
  }
  if(f>=on)depth=maxDepth;
  if(f>=.985&&iterations&&dist!=0&&answer.score>-1e90){
   if(route.debt){
    if(how){library.project(false,false);library.project(true,false);}
    route.init(answer);
   }
  }
  dist=f<.985?8:0;
  temperature=unit*factor;
  fee=unit*.072*penalty*exp(3.5*f*f);
  price=mu*(1+offset+bias*max(0.,1-f/.74));
  if(quench>0&&f>1-quench)temperature*=max(.13,(1-f)/quench);
  valid+=route.debt==0;
  if(how&&f>.4&&route.debt&&!(iterations&(gap-1)))library.project((iterations/gap)&1,how==2);
  if(jumpsEvery&&!(iterations&(jumpsEvery-1))&&reposition()){pass++;route.record();}
  if(library.period&&f>=library.begin&&!(iterations&(library.period-1)))library.capture();
  if(cadence&&f>.16&&!(iterations&(cadence-1))&&weave()){pass++;route.record();}
  library.push(f);
  if(epochs>0&&f>=next){
   library.checkpoint(min(stop,elapsed()+span*.025),price,fee,batch,policy);
   --epochs;next+=jump;
  }
  if(!shift){menu.update(++idx);if(idx==n)idx=0;}
  shift^=1;
  for(int j=0;j<256;j++)if(((j*97+19)%256<cross&&n>=12)?exchange():propose(f)){pass++;route.record();}
  iterations+=256;
 }
 if(trace)fprintf(stderr,"merges %d accepted %d large %d ",merged,accepted,large);
 if(trace)fprintf(stderr,"projects %d legal %d jumps %d ",library.projects,library.legalized,jumps);
 if(trace)fprintf(stderr,"swaps %.0f resets %d ",swaps,library.returns);
 if(trace)fprintf(stderr,"iters %lld tried %lld closed %lld deep %lld temp %.4f walk %.8f\n",iterations,attempts,closed,nested,temperature/unit,points(answer.score));
}
struct GroupSearch{
 static constexpr int K=64,W=512,H=65536;
 struct Group{
  int l,r,head,tail,lo,hi,len;
  I p,o;U blockers,candidates;
 };
 struct Node{
  U pending;int tail,slot;double score;
 };
 struct Candidate{double score;int source,block,bin;U mask;};
 struct Parent{short source,block;};
 Group g[K];Node left[W],right[W];Candidate queue[W*K];
 Parent chain[K][W];
 int id[M],owner[M],prefix[K],cut[K+2],m;
 I sumO[K],sumP[K];
 double w[K][K],pot[K],slack[K],gain[K][K],noise[4096];
 int best[H],epoch[H]={},generation=0;
 int degree=knob("DEG",12),width=clamp(int(knob("WIDTH",180)),8,W);
 double balance=knob("BAL",.35),regret=knob("REGRET",.13),noiseRate=knob("SCATTER",.068);
 int calls=0,wins=0;
 static int first(U s){return __builtin_ctzll(s);}
 static U bit(int i){return 1ULL<<i;}
 static U below(int i){return bit(i)-1;}
 // A reversed interval exchanges the roles of prices and token counts.
 void prepare(bool rev){
  int low=cut[0],high=cut[m];
  fill_n(owner,n+1,-1);
  for(int i=0;i<m;i++){
   auto&a=g[i];int j=rev?m-1-i:i;
   a.l=cut[j];a.r=cut[j+1];a.len=a.r-a.l;
   a.lo=0;a.hi=high-low-a.len;a.o=a.p=0;
   a.head=answer.p[rev?a.r-1:a.l];a.tail=answer.p[rev?a.l:a.r-1];
   for(int k=a.l;k<a.r;k++){
    int v=answer.p[k];auto &x=job[v];owner[v]=i;
    int off=rev?a.r-1-k:k-a.l;
    a.lo=max(a.lo,(rev?high-1-x.hi:x.lo-low)-off);
    a.hi=min(a.hi,(rev?high-1-x.lo:x.hi-low)-off);
    a.o+=x.len;a.p+=x.rate;
   }
   if(rev)swap(a.o,a.p);
   sumO[i+1]=sumO[i]+a.o;sumP[i+1]=sumP[i]+a.p;prefix[i+1]=prefix[i]+a.len;
  }
  int l=low?answer.p[low-1]:0,r=high<n?answer.p[high]:0;
  g[m].tail=rev?r:l;g[m].head=rev?l:r;
  double slope=1e6/max(1.,fixedQ+answer.g);
  for(int i=0;i<=m;i++){
   Group&t=g[i];t.blockers=0;
   if(i<m)for(int j=t.l;j<t.r;j++){
    auto&x=job[answer.p[j]];
    for(int u:(rev?x.after:x.before))if(owner[u]>=0&&owner[u]!=i)t.blockers|=bit(owner[u]);
   }
   for(int j=0;j<=m;j++){
    int a=t.tail,b=g[j].head;
    w[i][j]=cash(rev?edge[b][a]:edge[a][b],slope)/unit;
   }
   int v=t.tail,u=g[i==m?0:i+1].head;
   pot[i]=.5*(w[i][i==m?0:i+1]+((rev?menu.pay[v]:menu.ask[v])-(rev?menu.ask[u]:menu.pay[u]))/unit);
  }
  // Compare the best alternative sale with the best alternative purchase.
  for(int pass=0;pass<2;pass++)for(int i=0;i<=m;i++){
   int j=i==m?0:i+1;
   double hi=-3,lo=-3;
   for(int k=0;k<=m;k++){
    int t=k==m?0:k+1;
    if(k==i)continue;
    if(i!=t)hi=max(hi,w[i][t]-w[k][t]+pot[k]-pot[i]);
    if(k!=j)lo=max(lo,w[k][j]-w[i][j]+pot[i]-pot[k]);
   }
   pot[i]+=balance*.35*(hi-lo);slack[i]=max(0.,-.5*(hi+lo));
  }
  for(int v=0;v<=m;v++){
   auto&t=g[v];t.candidates=0;
   List ranking;
   for(int j=0;j<=m;j++){
    int k=j?j-1:m;
    gain[v][j]=w[v][j]-w[k][j]+pot[k]-pot[v];
    if(j<m&&v!=j){
     int ref=prefix[v==m?0:v+1];
     double d=.003*abs(prefix[j]-ref)+.04*max({g[j].lo-ref,ref-g[j].hi,0});
     ranking.add(j,gain[v][j]-min(.7,d),min(degree,L));
    }
   }
   for(int i=0;i<ranking.cnt;i++)t.candidates|=bit(ranking.v[i]);
  }
 }
 void select(){
  double rank[M],slope=1.e6/max(1.,fixedQ+answer.g);
  int a=dice.pick(n),b=a;
  if(dice.pick(4)!=0){
   double cost=1.e9;
   for(int i=0;i<14;i++){
    int j=dice.pick(n-1)+1,u=answer.p[j-1];auto&q=menu.out[u];if(!q.cnt)continue;
    int k=owner[q.v[dice.pick(min(10,q.cnt))]];
    if(!k||abs(k-j)>n*.54)continue;
    int v=answer.p[k-1],x=answer.p[j],y=answer.p[k];
    double value=cash(edge[u][x],slope)+cash(edge[v][y],slope)-cash(edge[u][y],slope)-menu.ask[v]-menu.pay[x];
    if(value<cost){a=j;b=k;cost=value;}
   }
  }
  m=min(n,42+dice.pick(22));
  double lane=(1.+dice.uniform()*3.)*m,mix=dice.uniform()*.7;
  for(int k=1;k<n;k++){
   int u=answer.p[k-1],v=answer.p[k];int dist=min(abs(k-a),abs(k-b));
   double h=(cash(edge[u][v],slope)-menu.ask[u]-menu.pay[v])/unit;
   rank[k]=dist/lane+mix*h+.08*min(1.,menu.strong[u]/12.)+dice.uniform()*.22;
   id[k-1]=k;
  }
  nth_element(id,id+m-1,id+n-1,[&](int a,int b){return rank[a]<rank[b];});
  sort(id,id+m-1);
  copy_n(id,m-1,cut+1);cut[0]=max(0,cut[1]-1-dice.pick(5));cut[m]=min(n,cut[m-1]+1+dice.pick(5));
  if(cut[0]<7)cut[0]=0;
  if(n-cut[m]<7)cut[m]=n;
 }
 bool attempt(double stop){
  for(int i=0;i<n;i++)owner[answer.p[i]]=i;
  select();bool rev=dice.bits()&1;prepare(rev);
  U all=below(m);auto curr=left,next=right;int count=1;
  curr[0]={all,m,0,0};
  double tax=regret*(.2+1.6*dice.uniform()),amp=noiseRate*dice.uniform(),costScale=mu/unit,low=-1;
  int top=-1,end=0,last=0;double high=1e-8;
  for(int k=0;k<m&&count;k++){
   if(!(k%4)&&elapsed()>=stop)break;
   ++generation;int buckets[384]={},size=0;U tail=all&~below(k+1);
   for(int s=0;s<count;s++){
    const auto&t=curr[s];auto r=t.pending;
    int lead=first(r),deadline=100000,forced=-1;
    U test=r;
    while(test){int i=first(test);test&=test-1;if(g[i].hi<deadline)deadline=g[i].hi,forced=i;}
    if(t.slot>deadline)continue;
    U roots=r&~(r<<1);
    U adj=(g[t.tail].candidates|roots|bit(lead+1))&r;
    if(deadline==t.slot)adj=bit(forced);
    while(adj){
     int i=first(adj);adj&=adj-1;auto&x=g[i];
     if(x.lo>t.slot||x.hi<t.slot||(i!=forced&&t.slot+x.len>deadline)||(x.blockers&r))continue;
     I oc=0,pc=0;U pre=below(i)&r;
     while(pre){
      int l=first(pre),h=l+first(~(pre>>l));
      oc+=sumO[h]-sumO[l];pc+=sumP[h]-sumP[l];pre&=~below(h);
     }
     double score=t.score+gain[t.tail][i]-(x.o*pc-x.p*oc)*costScale;
     U mask=r^bit(i);
     if(mask==tail&&score+gain[i][k+1]>high){high=score+gain[i][k+1];top=s;end=k;last=i;}
     int gaps=__builtin_popcountll(mask&~(mask<<1));
     double fit=score-gaps*tax+noise[dice.bits()&4095]*amp;
     if(fit<low-.18&&count>width/2&&mask!=tail)continue;
     unsigned j=(mask*0x9e3779b97f4a7c15ull+U(i)*0xbf58476d1ce4e5b9ull)>>48;
     int z=best[j];
     if(epoch[j]==generation&&queue[z].mask==mask&&queue[z].block==i){
      if(score<=queue[z].score)continue;
      --buckets[queue[z].bin];
     }else{epoch[j]=generation;best[j]=z=size++;}
     int bin=116+int(clamp((fit-low)*130.,-116.,267.));buckets[bin]++;
     queue[z]={score,s,i,bin,mask};
    }
   }
   int take=width,b=383;
   while(b>0&&take>buckets[b])take-=buckets[b--];
   low=size>=width?low+(b-116)/130.:max(low-.15,-2.);
   count=0;
   for(int z=0;z<size&&count<width;z++){
    auto&x=queue[z];if(x.bin<b||(x.bin==b&&take--<=0))continue;
    chain[k][count]={(short)x.source,(short)x.block};
    next[count++]={x.mask,x.block,curr[x.source].slot+g[x.block].len,x.score};
   }
   swap(curr,next);
  }
  if(top<0)return false;
  int order[K];order[end]=last;
  for(int i=end;i-->0;){auto &item=chain[i][top];order[i]=item.block;top=item.source;}
  int output[M];copy_n(answer.p,n,output);
  int at=rev?cut[m]-prefix[end+1]:cut[0];
  for(int i=0;i<=end;i++){
   auto &x=g[order[rev?end-i:i]];
   for(int j=x.l;j<x.r;j++)output[at++]=answer.p[j];
  }
  return answer.evaluate(output);
 }
 void run(double stop){
  if(n<16)return;
  double f=answer.score;
  for(int i=0;i<4096;i++)noise[i]=-log(-log((i+.5)/4096.));
  while(elapsed()<stop){wins+=attempt(stop);++calls;}
  if(trace)fprintf(stderr,"groupCalls %d wins %d groupGain %.8f\n",calls,wins,points(answer.score)-points(f));
 }
} groups;

int main(){
 CPU_START=clock();T_START=chrono::steady_clock::now();
 budget=getenv("ROUTE_TL")?atof(getenv("ROUTE_TL")):4.75;check=getenv("CHECK");trace=getenv("TRACE");
 dice.a=U(knob("ROUTE_RNG",12345))*11995408973635179863ull+1;
 load();seed();
 if(n<11)tiny();
 else{
  rescueBudget();
  if(answer.score>-1e90){
   route.init(answer);menu.prepare();
   if(trace)fprintf(stderr,"initial %.7f cost %.5f unit %.4f\n",points(answer.score),route.bill*mu/1e6,unit);
   walk.run(budget*knob("WALK",.857));
   library.solve(min(budget*.979,elapsed()+budget*.105));
   if(knob("GROUP",1)>0)groups.run(budget*.995);
  }
 }
 auto&res=answer.score<-1e90?cheap:answer;
 for(int k=0;k<n;k++)printf("%d%c",res.p[k],k==n-1?'\n':' ');
}
