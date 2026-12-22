#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#else
#define HX
#define LX
#define CW
#endif
using namespace std;
using ll=long long;
static chrono::steady_clock::time_point T_START;
static clock_t CPU_START;
static bool CPU_BUDGET=false;
#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);
static double processCPU(){
 uint64_t c=0,e=0,k=0,u=0;
 if(!GetProcessTimes((void*)(intptr_t)-1,&c,&e,&k,&u))return-1.0;
 return(double)(k+u)*1e-7;
}
#else
#include <sys/resource.h>
static double processCPU(){
 rusage r;
 if(getrusage(RUSAGE_SELF,&r))return-1.0;
 return r.ru_utime.tv_sec+r.ru_stime.tv_sec+1e-6*(r.ru_utime.tv_usec+r.ru_stime.tv_usec);
}
#endif
static double elapsed(){
 double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();
 if(!CPU_BUDGET)return wall;
 static double lastWall=-1.0,lastCPU=0.0;
 if(wall-lastWall>0.005){
  double c=processCPU();
  lastCPU=c>=0.0?c:wall;
  lastWall=wall;
 }
 // Interpolation can run ahead of a coarse process time sample.
 // Preserve monotonicity without charging the search for preemption.
 static double used=0.;
 used=max(used,lastCPU+(wall-lastWall));
 // The hard CPU target stays at 4.75 s. Under time sharing, still
 // make progress at half the wall rate even if a CPU sample stalls.
 return max(used,.5*wall);
}
#else
static double elapsed(){
 double wall=chrono::duration<double>(chrono::steady_clock::now()-T_START).count();
 if(!CPU_BUDGET)return wall;
 double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;
 return max(cpu,wall*(4.75/4.82));
}
#endif
struct RNG{
 uint64_t s;
 explicit RNG(uint64_t x):s(x?x:88172645463325252ULL){
 }
 uint64_t next(){
  s^=s<<13;
  s^=s>>7;
  s^=s<<17;
  return s;
 }
 double uni(){
  return(next()>>11)*(1.0/9007199254740992.0);
 }
 int range(int n){
  return(int)(((next()>>32)*(uint64_t)(uint32_t)n)>>32);
 }
}
;
static const char*envs(const char*k,const char*d){
 const char*v=getenv(k);
 return v?v:d;
}
static vector<char>IN;
static size_t IP=0;
static void readAll(){
 IN.resize(1<<22);
 size_t len=0;
 for(;;){
  if(len==IN.size())IN.resize(IN.size()*2);
  size_t r=fread(IN.data()+len,1,IN.size()-len,stdin);
  if(r==0)break;
  len+=r;
 }
 IN.resize(len);
 IN.push_back(0);
}
static void skipWs(){
 while(IN[IP]&&(IN[IP]==' '||IN[IP]=='\n'||IN[IP]=='\r'||IN[IP]=='\t'||IN[IP]=='\v'||IN[IP]=='\f'))IP++;
}
static ll readInt(){
 skipWs();
 ll v=0;
 while(IN[IP]>='0'&&IN[IP]<='9')v=v*10+(IN[IP++]-'0');
 return v;
}
static uint32_t readMilli(){
 skipWs();
 uint32_t v=0;
 while(IN[IP]>='0'&&IN[IP]<='9')v=v*10+(uint32_t)(IN[IP++]-'0');
 v*=1000;
 if(IN[IP]=='.'){
  IP++;
  uint32_t scale=100;
  while(IN[IP]>='0'&&IN[IP]<='9'){
   v+=scale*(uint32_t)(IN[IP++]-'0');
   scale/=10;
  }
 }
 return v;
}
static double readReal(){
 skipWs();
 double v=0;
 while(IN[IP]>='0'&&IN[IP]<='9')v=v*10+(IN[IP++]-'0');
 if(IN[IP]=='.'){
  IP++;
  double f=0.1;
  while(IN[IP]>='0'&&IN[IP]<='9'){
   v+=(IN[IP++]-'0')*f;
   f*=0.1;
  }
 }
 return v;
}
static int N;
static ll L0,B;
static vector<double>Qv;
static vector<ll>O,PIN,POUT;
static vector<uint32_t>SR;
static vector<vector<int>>succ,pred;
static vector<int>lo,hi;
static double Qsum,U;
static inline uint32_t sr(int a,int b){
 return(a<0||b<0)?0u:SR[(size_t)a*N+b];
}
static inline double sv(int a,int b){
 return(a<0||b<0)?0.0:(double)(SR[(size_t)a*N+b]&0x1FFFFu)*0.001;
}
static inline double rv(int a,int b){
 return(a<0||b<0)?0.0:(double)(SR[(size_t)a*N+b]>>17)*0.001;
}
static inline double logq(double G){
 return U==0?0.0:log(max(Qsum+G,1e-12));
}
static double INV_B=1.0;
static inline double dlogqFast(double G,double invQG,double dG){
 if(U==0)return 0.0;
 if(invQG>1.0||Qsum+G+dG<1.0)return logq(G+dG)-logq(G);
 double x=dG*invQG;
 if(x>=0.05||x<=-0.05)return logq(G+dG)-logq(G);
 return x*(1.0-x*(0.5-x*(1.0/3.0-x*0.25)));
}
static inline double fastAccept(double z){
 double zc=z>-20.0?z:-20.0;
 zc=zc<0.0?zc:0.0;
 int32_t bits=(int32_t)(12102203.0f*(float)zc+1064986823.0f);
 float r;
 memcpy(&r,&bits,sizeof r);
 double v=z>-20.0?(double)r:0.0;
 return z>=0.0?1.0:v;
}
static bool mirrored;
static ll anchorCost;
static ll fullCost(const vector<int>&p){
 ll ctx=0,c=anchorCost;
 for(int a:p){
  c+=PIN[a]*ctx;
  ctx+=O[a];
 }
 return c;
}
static void fullGEi(const vector<int>&p,ll&Gi,ll&Ei){
 Gi=Ei=0;
 for(int k=0;k+1<N;k++){
  uint32_t v=SR[(size_t)p[k]*N+p[k+1]];
  Gi+=v&0x1FFFFu;
  Ei+=v>>17;
 }
}
static void fullGE(const vector<int>&p,double&G,double&E){
 ll Gi,Ei;
 fullGEi(p,Gi,Ei);
 G=(double)Gi*0.001;
 E=(double)Ei*0.001;
}
static double scoreF(const vector<int>&p){
 double G,E;
 fullGE(p,G,E);
 return logq(G)-(double)fullCost(p)/(double)B-0.002*E;
}
static bool validOrder(const vector<int>&p){
 if((int)p.size()!=N)return false;
 vector<int>pos(N,-1);
 for(int k=0;k<N;k++){
  if(p[k]<0||p[k]>=N||pos[p[k]]!=-1)return false;
  pos[p[k]]=k;
 }
 for(int u=0;u<N;u++){
  if(pos[u]<lo[u]||pos[u]>hi[u])return false;
  for(int v:succ[u])if(pos[u]>=pos[v])return false;
 }
 return true;
}
struct Data{int o,p;int16_t e,l;};
static Data data0[505];
static vector<int>topo;
static int ANC_W=0;
static vector<uint64_t>ANC_BS,DESC_BS;
static inline bool isAnc(int a,int b){
 return(ANC_BS[(size_t)a*ANC_W+(b>>6)]>>(b&63))&1ULL;
}
static inline bool hasInter(int a,int b){
 const uint64_t*da=&DESC_BS[(size_t)a*ANC_W],*ab=&ANC_BS[(size_t)b*ANC_W];
 for(int w=0;w<ANC_W;++w)if(da[w]&ab[w])return true;
 return false;
}
static inline bool canBeAdj(int a,int b){
 return a!=b&&!isAnc(a,b)&&max(lo[a]+1,lo[b])<=min(hi[a]+1,hi[b])&&!hasInter(a,b);
}
CW static void propagateWindows(){
 vector<int>indeg(N,0);
 for(int u=0;u<N;u++)for(int v:succ[u])indeg[v]++;
 topo.clear();
 vector<int>st;
 for(int u=0;u<N;u++)if(!indeg[u])st.push_back(u);
 while(!st.empty()){
  int u=st.back();
  st.pop_back();
  topo.push_back(u);
  for(int v:succ[u])if(--indeg[v]==0)st.push_back(v);
 }
 int W=(N+63)/64;
 ANC_W=W;
 vector<uint64_t>desc((size_t)N*W,0),anc((size_t)N*W,0);
 for(int i=N-1;i>=0;i--){
  int u=topo[i];
  for(int v:succ[u]){
   desc[(size_t)u*W+v/64]|=1ULL<<(v%64);
   for(int w=0;w<W;w++)desc[(size_t)u*W+w]|=desc[(size_t)v*W+w];
  }
 }
 for(int i=0;i<N;i++){
  int v=topo[i];
  for(int u:pred[v]){
   anc[(size_t)v*W+u/64]|=1ULL<<(u%64);
   for(int w=0;w<W;w++)anc[(size_t)v*W+w]|=anc[(size_t)u*W+w];
  }
 }
 ANC_BS=anc;
 DESC_BS=desc;
 auto members=[&](const vector<uint64_t>&bs,int u){
  vector<int>out;
  for(int w=0;w<W;w++){
   uint64_t x=bs[(size_t)u*W+w];
   while(x){
    int b=__builtin_ctzll(x);
    out.push_back(w*64+b);
    x&=x-1;
   }
  }
  return out;
 }
 ;
 for(int round=0;round<4;round++){
  bool changed=false;
  for(int i=N-1;i>=0;i--){
   int u=topo[i];
   vector<int>d=members(desc,u);
   if(d.empty())continue;
   vector<int>hs;
   for(int v:d)hs.push_back(hi[v]);
   sort(hs.begin(),hs.end());
   int best=hi[u];
   for(size_t k=0;k<hs.size();k++)best=min(best,hs[k]-(int)(k+1));
   if(best<hi[u]){
    hi[u]=best;
    changed=true;
   }
  }
  for(int i=0;i<N;i++){
   int v=topo[i];
   vector<int>a=members(anc,v);
   if(a.empty())continue;
   vector<int>ls;
   for(int u:a)ls.push_back(lo[u]);
   sort(ls.rbegin(),ls.rend());
   int best=lo[v];
   for(size_t k=0;k<ls.size();k++)best=max(best,ls[k]+(int)(k+1));
   if(best>lo[v]){
    lo[v]=best;
    changed=true;
   }
  }
  if(!changed)break;
 }
}
static bool edfFrom(const vector<char>&placed,int start,vector<int>*out=nullptr){
 vector<int>indeg(N,0);
 for(int u=0;u<N;u++)if(!placed[u])for(int v:succ[u])indeg[v]++;
 vector<vector<int>>bucket(N+1);
 priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>ready;
 auto release=[&](int v,int k){
  if(lo[v]<=k)ready.push({
   hi[v],v
  }
  );
  else bucket[lo[v]].push_back(v);
 }
 ;
 for(int u=0;u<N;u++)if(!placed[u]&&indeg[u]==0)release(u,start);
 for(int k=start;k<N;k++){
  for(int v:bucket[k])ready.push({
   hi[v],v
  }
  );
  bucket[k].clear();
  if(ready.empty())return false;
  auto[h,v]=ready.top();
  ready.pop();
  if(h<k)return false;
  if(out)out->push_back(v);
  for(int w:succ[v])if(--indeg[w]==0)release(w,k+1);
 }
 return true;
}
template<class Priority,class OnPick>static vector<int>listSchedule(Priority priority,OnPick onPick){
 vector<int>incoming(N),due(N),order;
 vector<char>placed(N);
 for(int v=0;v<N;++v){
  incoming[v]=pred[v].size();
  ++due[hi[v]];
 }
 for(int k=0;k<N;++k){
  int count=0,cut=k;
  for(;cut<N;++cut){
   count+=due[cut];
   if(count>=cut-k+1)break;
  }
  int best=-1,last=k?order.back():-1;
  double value=-numeric_limits<double>::infinity();
  for(int v=0;v<N;++v){
   if(placed[v]||incoming[v]||lo[v]>k||hi[v]>cut||hi[v]<k)continue;
   double x=priority(last,v);
   if(x>value){
    best=v;
    value=x;
   }
  }
  if(best<0)return{
  }
  ;
  order.push_back(best);
  placed[best]=1;
  --due[hi[best]];
  for(int v:succ[best])--incoming[v];
  onPick(best);
 }
 return order;
}
static vector<int>scheduleBy(const function<double(int,int)>&priority){
 return listSchedule(priority,[](int){
 }
 );
}
static vector<int>repairToward(const vector<int>&desired){
 vector<int>rank(N);
 for(int k=0;k<N;k++)rank[desired[k]]=k;
 return scheduleBy([&](int,int v){
  return-(double)rank[v];
 }
 );
}
static double QG_EST=1.0;
static inline double wEdge(int a,int b){
 return sv(a,b)-0.002*QG_EST*rv(a,b);
}
static double smithRatio(int v){
 return O[v]==0?1e18:(double)PIN[v]/(double)O[v];
}
struct Dinic{
 struct E{
  int to;
  double cap;
  int rev;
 }
 ;
 vector<vector<E>>g;
 vector<int>lvl,it;
 explicit Dinic(int n):g(n),lvl(n),it(n){
 }
 void add(int a,int b,double c){
  g[a].push_back({
   b,c,(int)g[b].size()
  }
  );
  g[b].push_back({
   a,0,(int)g[a].size()-1
  }
  );
 }
 bool bfs(int s,int t){
  fill(lvl.begin(),lvl.end(),-1);
  lvl[s]=0;
  vector<int>q{
   s
  }
  ;
  for(size_t i=0;i<q.size();i++)for(auto&e:g[q[i]])if(e.cap>1e-12&&lvl[e.to]<0){
   lvl[e.to]=lvl[q[i]]+1;
   q.push_back(e.to);
  }
  return lvl[t]>=0;
 }
 double dfs(int v,int t,double f){
  if(v==t)return f;
  for(int&i=it[v];i<(int)g[v].size();i++){
   E&e=g[v][i];
   if(e.cap>1e-12&&lvl[e.to]==lvl[v]+1){
    double d=dfs(e.to,t,min(f,e.cap));
    if(d>1e-12){
     e.cap-=d;
     g[e.to][e.rev].cap+=d;
     return d;
    }
   }
  }
  return 0;
 }
 double flow(int s,int t){
  double f=0;
  while(bfs(s,t)){
   fill(it.begin(),it.end(),0);
   while(double d=dfs(s,t,1e300))f+=d;
  }
  return f;
 }
 vector<char>sourceSide(int s){
  vector<char>seen(g.size(),0);
  vector<int>q{
   s
  }
  ;
  seen[s]=1;
  for(size_t i=0;i<q.size();i++)for(auto&e:g[q[i]])if(e.cap>1e-12&&!seen[e.to]){
   seen[e.to]=1;
   q.push_back(e.to);
  }
  return seen;
 }
}
;
static vector<int>smithWithin(const vector<char>&inSet){
 vector<int>left(N,0);
 for(int v=0;v<N;v++)if(inSet[v])for(int u:pred[v])if(inSet[u])left[v]++;
 priority_queue<pair<double,int>>pq;
 for(int v=0;v<N;v++)if(inSet[v]&&!left[v])pq.push({
  smithRatio(v),-v
 }
 );
 vector<int>out;
 while(!pq.empty()){
  int v=-pq.top().second;
  pq.pop();
  out.push_back(v);
  for(int w:succ[v])if(inSet[w]&&--left[w]==0)pq.push({
   smithRatio(w),-w
  }
  );
 }
 return out;
}
CW static vector<int>sidneyOrder(double deadline){
 vector<char>rem(N,1);
 int remCount=N;
 vector<int>out;
 while(remCount>0&&elapsed()<deadline){
  vector<int>avail;
  for(int v=0;v<N;v++)if(rem[v]){
   bool ok=true;
   for(int u:pred[v])if(rem[u]){
    ok=false;
    break;
   }
   if(ok)avail.push_back(v);
  }
  int zero=-1;
  for(int v:avail)if(O[v]==0){
   zero=v;
   break;
  }
  if(zero>=0){
   out.push_back(zero);
   rem[zero]=0;
   remCount--;
   continue;
  }
  int bestV=avail[0];
  for(int v:avail)if(smithRatio(v)>smithRatio(bestV))bestV=v;
  vector<char>A(N,0);
  A[bestV]=1;
  double lambda=smithRatio(bestV),scale=1;
  for(int v=0;v<N;v++)if(rem[v])scale+=PIN[v]+lambda*O[v];
  for(int iter=0;iter<40;iter++){
   int s=N,t=N+1;
   Dinic d(N+2);
   double pos=0;
   for(int v=0;v<N;v++)if(rem[v]){
    double w=PIN[v]-lambda*O[v];
    if(w>0){
     d.add(s,v,w);
     pos+=w;
    }
    else if(w<0)d.add(v,t,-w);
    for(int u:pred[v])if(rem[u])d.add(v,u,1e300);
   }
   double f=d.flow(s,t);
   if(pos-f<=1e-9*scale)break;
   vector<char>side=d.sourceSide(s),C(N,0);
   double sp=0,so=0;
   int cnt=0;
   for(int v=0;v<N;v++)if(rem[v]&&side[v]){
    C[v]=1;
    sp+=PIN[v];
    so+=O[v];
    cnt++;
   }
   if(!cnt||so<=0)break;
   double nl=sp/so;
   if(nl<=lambda*(1+1e-12))break;
   lambda=nl;
   A=C;
  }
  vector<int>part=smithWithin(A);
  for(int v:part){
   out.push_back(v);
   rem[v]=0;
   remCount--;
  }
 }
 if(remCount>0)for(int v:smithWithin(rem))out.push_back(v);
 return out;
}
CW static void jointSeeds(vector<pair<string,vector<int>>>&seeds,RNG&rng,double deadline){
 vector<ll>extra(N*N),initial(N);
 for(int u=0;u<N;++u)for(int v=0;v<N;++v){
  ll inversion=max(0LL,O[v]*PIN[u]-O[u]*PIN[v]);
  extra[u*N+v]=inversion;
  initial[v]+=inversion;
 }
 const double prices[]={
  1,4,0.3,12,2,0.75,0.1,30,1.5,6,0.5,1000
 }
 ;
 for(double price:prices){
  if(elapsed()>deadline)break;
  auto loss=initial;
  auto value=[&](int last,int v){
   return wEdge(last,v)/QG_EST-price*double(loss[v])/B+0.04*rng.uni()/N;
  }
  ;
  auto picked=[&](int u){
   for(int v=0;v<N;++v)loss[v]-=extra[u*N+v];
  }
  ;
  auto order=listSchedule(value,picked);
  if(validOrder(order))seeds.push_back({
   "joint",std::move(order)
  }
  );
 }
}
static vector<int>assignment(const vector<double>&w,int n,double sign){
 const double INF=numeric_limits<double>::infinity();
 vector<double>u(n+1,0),v(n+1,0),minv(n+1);
 vector<int>p(n+1,0),way(n+1,0);
 vector<char>used(n+1);
 for(int i=1;i<=n;i++){
  p[0]=i;
  int j0=0;
  fill(minv.begin(),minv.end(),INF);
  fill(used.begin(),used.end(),0);
  do{
   used[j0]=1;
   int i0=p[j0],j1=0;
   double delta=INF;
   const double*row=&w[(size_t)(i0-1)*n];
   for(int j=1;j<=n;j++)if(!used[j]){
    double cur=sign*row[j-1]-u[i0]-v[j];
    if(cur<minv[j]){
     minv[j]=cur;
     way[j]=j0;
    }
    if(minv[j]<delta){
     delta=minv[j];
     j1=j;
    }
   }
   for(int j=0;j<=n;j++)if(used[j]){
    u[p[j]]+=delta;
    v[j]-=delta;
   }
   else minv[j]-=delta;
   j0=j1;
  }
  while(p[j0]!=0);
  do{
   int j1=way[j0];
   p[j0]=p[j1];
   j0=j1;
  }
  while(j0);
 }
 return p;
}
struct Calendar{double r,unit;double gap(int,int)const{return 0.;}};static double tax[505][505];
// The price of forcing or losing an arc in a directed assignment.
// Each vertex of the residual graph represents a matched row. Moving
// from a to b means that a takes b's column, leaving b to reroute.
// Close this exchange by its shortest alternating path back to a.
HX
struct Exclusion{
 static constexpr int big=268435456;
 static constexpr int scale=8192;
 int dist[505][512],row[505],col[505],second[505];
 int change[505][505];
 void measure(const vector<double>&score,int n){
  auto owner=assignment(score,n,-1);
  for(int k=0;k<n;k++){
   int u=owner[k+1]-1;
   row[u]=k;col[k]=u;
  }
  for(int a=0;a<n;a++){
   int self=int(score[a*n+row[a]]);
   for(int b=0;b<n;b++)dist[a][b]=self-int(score[a*n+row[b]]);
  }
  for(int k=0;k<n;k++){
   for(int i=0;i<n;i++){
    int a=dist[i][k];
    if(i==k||a>=big/2)continue;
    int* d=dist[i];
    for(int j=0;j<n;j++)d[j]=min(d[j],a+dist[k][j]);
   }
  }
  for(int a=0;a<n;a++){
   int best=big,base=int(score[a*n+row[a]]);
   for(int j=0;j<n;j++){
    if(j==row[a])continue;
    int v=base-int(score[a*n+j])+dist[col[j]][a];
    change[a][j]=v;best=min(best,v);
   }
   second[a]=best;
   change[a][row[a]]=-best;
  }
 }
 void run(const Calendar&cal,const float mass[][505],bool fitted){
  int n=N+1;
  vector<double> score(n*n,-big);
  for(int i=0;i<N;i++){
   if(lo[i]==0)score[N*n+i]=0;
   if(hi[i]+1==N)score[i*n+N]=0;
   for(int j=0;j<N;j++){
    double p=mass[i][j];
    if(!p)continue;
    double x=(sv(i,j)*cal.r-.002*rv(i,j)-.21*tax[i][j])/cal.unit;
    double z=fitted?.075*log(max(1.e-12,p)):x-.026*min(6.,cal.gap(i,j));
    score[i*n+j]=round(clamp(z,-9.,9.)*scale);
   }
  }
  measure(score,n);
 }
} exclusion;
LX

// Contract a -> b. Every third job is now on one side of both, and
// the number assigned to the left has to fit the common slot range.
// Costs below are measured relative to independent legal pair minima.
struct BlockFee{
 ll right[505][505],left[505][505];
 int side[505][505];
 void prepare(){
  for(int a=0;a<N;a++)for(int k=0;k<N;k++){
   ll diff=O[a]*PIN[k]-O[k]*PIN[a];
   int s=(isAnc(a,k)||hi[k]<=lo[a])?-1:(isAnc(k,a)||hi[a]<=lo[k])?1:0;
   ll base=s<0?0:s>0?diff:min(0LL,diff);
   right[a][k]=diff-base;left[a][k]=-base;side[a][k]=s;
  }
 }
 struct Value{ll price,card;int pref;};
 Value operator()(int a,int b)const{
  int l=max(lo[a],lo[b]-1),h=min(hi[a],hi[b]-1);
  int used=0,nl=0,nr=0;
  ll pay=right[a][b],q[505],z[505];
  if(l>h||side[a][b]<0)return {B,0,l};
  for(int k=0;k<N;k++)if(k!=a&&k!=b){
   ll v=left[a][k]+left[b][k];
   ll w=right[a][k]+right[b][k];
   bool pre=side[a][k]<0||side[b][k]<0||hi[k]<=l+1;
   bool post=side[a][k]>0||side[b][k]>0||lo[k]>=h;
   if(pre&&post)return {B,0,l};
   if(pre)pay+=v,used++;
   else if(post)pay+=w;
   else if(v<w)pay+=v,q[nl++]=w-v;
   else pay+=w,z[nr++]=v-w;
  }
  int total=used+nl;
  auto extra=[&](ll *p,int n,int m)->ll{
   if(m<=0)return 0;
   if(m>n)return B;
   if(m<n)nth_element(p,p+m,p+n);
   return accumulate(p,p+m,0LL);
  };
  ll increase=total>h?extra(q,nl,total-h):extra(z,nr,l-total);
  return {pay+increase,increase,clamp(total,l,h)};
 }
} blockFee;

int main(){
 RNG r(988739);
 long long arcs=0,prices=0,legal=0;
 const int M=Exclusion::big;
 for(int n=2;n<=9;n++)for(int trial=0;trial<90;trial++){
  vector<double>w(n*n,-M);vector<int> p(n),rho(n),rev(n);
  iota(rho.begin(),rho.end(),0);
  for(int i=1;i<n;i++)swap(rho[i],rho[r.range(i+1)]);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(rho[a]==b||r.range(4))
   w[a*n+b]=r.range(2)?r.range(19)-9:r.range(80000)-40000;
  exclusion.measure(w,n);
  int best=-M,forced[10][10],losing[10];
  fill_n(losing,n,-M);
  for(int i=0;i<n;i++)fill_n(forced[i],n,-M);
  iota(p.begin(),p.end(),0);
  do{
   int v=0;
   for(int i=0;i<n;i++){int a=w[n*i+p[i]];if(a==-M){v=-M;break;}v+=a;}
   if(v==-M)continue;
   best=max(best,v);
   for(int i=0;i<n;i++){
    forced[i][p[i]]=max(forced[i][p[i]],v);
    if(p[i]!=exclusion.row[i])losing[i]=max(losing[i],v);
   }
  }while(next_permutation(p.begin(),p.end()));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   int x=exclusion.change[i][j];
   if(j==exclusion.row[i]){
    if(losing[i]==-M?x>=-M/2:x!=losing[i]-best)abort();
   }else if(forced[i][j]==-M?x<=M/2:x!=best-forced[i][j])abort();
   ++arcs;
  }
  N=n;B=1000000000;
  O.resize(N);PIN.resize(N);lo.resize(N);hi.resize(N);ANC_W=1;ANC_BS.assign(N,0);
  for(int i=0;i<n;i++){
   O[i]=r.range(201);PIN[i]=r.range(1001);
   lo[i]=r.range(i+1);hi[i]=i+r.range(n-i);
   for(int j=0;j<i;j++)if(r.range(9)==1)ANC_BS[i]|=ANC_BS[j]|(1ULL<<j);
  }
  blockFee.prepare();
  ll charge[10][10],side[10][10];
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){
   charge[a][b]=blockFee(a,b).price;
   if(charge[a][b]<0)abort();
   ll ab=O[a]*PIN[b],ba=O[b]*PIN[a];
   side[a][b]=(hi[a]<=lo[b]||isAnc(b,a))?0:(hi[b]<=lo[a]||isAnc(a,b))?ab-ba:max(0LL,ab-ba);
   ++prices;
  }
  do{
   int mask=0;
   bool ok=true;
   for(int i=0;i<n;i++){
    int a=p[i];
    if(i<lo[a]||i>hi[a]||(ANC_BS[a]&~mask)){ok=false;break;}
    mask|=1<<a;
   }
   if(!ok)continue;
   ++legal;
   for(int i=0;i+1<n;i++){
    int a=p[i],b=p[i+1];ll price=side[a][b];
    for(int j=0;j<i;j++)price+=side[p[j]][a]+side[p[j]][b];
    for(int j=i+2;j<n;j++)price+=side[a][p[j]]+side[b][p[j]];
    if(charge[a][b]>price)abort();
    ++prices;
   }
  }while(next_permutation(p.begin(),p.end()));
 }
 printf("arcs %lld prices %lld legal %lld\n",arcs,prices,legal);
}

