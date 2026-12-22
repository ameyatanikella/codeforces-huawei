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
CW static vector<int>cycleCoverPath(double&coverBound){
 int n=N+1;
 const double FORBID=-1e7;
 vector<double>w((size_t)n*n,FORBID);
 for(int a=0;a<N;a++)for(int b=0;b<N;b++){
  if(!canBeAdj(a,b))continue;
  w[(size_t)a*n+b]=wEdge(a,b);
 }
 for(int v=0;v<N;v++){
  if(lo[v]==0)w[(size_t)N*n+v]=0;
  if(hi[v]==N-1)w[(size_t)v*n+N]=0;
 }
 auto p=assignment(w,n,-1);
 vector<int>nxt(n);
 for(int j=1;j<=n;j++)nxt[p[j]-1]=j-1;
 coverBound=0;
 for(int a=0;a<n;a++)coverBound+=w[(size_t)a*n+nxt[a]];
 vector<int>cyc(n,-1);
 auto label=[&](){
  fill(cyc.begin(),cyc.end(),-1);
  int c=0;
  for(int s=0;s<n;s++)if(cyc[s]<0){
   int x=s;
   while(cyc[x]<0){
    cyc[x]=c;
    x=nxt[x];
   }
   c++;
  }
  return c;
 }
 ;
 int ncyc=label();
 while(ncyc>1){
  double best=-numeric_limits<double>::infinity();
  int ba=-1,bb=-1;
  for(int a=0;a<n;a++){
   double wa=w[(size_t)a*n+nxt[a]];
   for(int b=a+1;b<n;b++)if(cyc[a]!=cyc[b]){
    double g=w[(size_t)a*n+nxt[b]]+w[(size_t)b*n+nxt[a]]-wa-w[(size_t)b*n+nxt[b]];
    if(g>best){
     best=g;
     ba=a;
     bb=b;
    }
   }
  }
  swap(nxt[ba],nxt[bb]);
  ncyc=label();
 }
 vector<int>path;
 for(int x=nxt[N];x!=N;x=nxt[x])path.push_back(x);
 return path;
}
HX
struct State{
 vector<int>p,pos;
 vector<ll>PO,PP;
 ll cost=0,Gi=0,Ei=0;
 double G=0,E=0,invQG=1.0;
 void syncGE(){
  G=(double)Gi*0.001;
  E=(double)Ei*0.001;
  invQG=(Qsum+G>=1.0)?(1.0/(Qsum+G)):2.0;
 }
 void init(const vector<int>&perm){
  p=perm;
  pos.assign(N,0);
  PO.assign(N+1,0);
  PP.assign(N+1,0);
  rebuild(0,N-1);
  cost=fullCost(p);
  fullGEi(p,Gi,Ei);
  syncGE();
 }
 void rebuild(int a,int c){
  for(int k=a;k<=c;k++){
   pos[p[k]]=k;
   PO[k+1]=PO[k]+O[p[k]];
   PP[k+1]=PP[k]+PIN[p[k]];
  }
 }
 double F()const{
  return logq(G)-(double)cost*INV_B-0.002*E;
 }
 int at(int k)const{
  return(k<0||k>=N)?-1:p[k];
 }
}
;
struct Move{
 int type=0,a=0,b=0,c=0,dGi=0,dEi=0,j=0;
 ll dC=0;
}
;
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

static vector<vector<int>>preferred;
static vector<int>PREF,PREFN;
// Approximate loss if each outgoing or incoming link has to take its next-best alternative.
static double res[505],bid[505],weight[505][505],alpha,bPrice,gammaX;
static int depth;
// Cheapest possible change in the interactions incident on u at a given slot.
// A forced predecessor is already left of u. Sort the savings of the others.
// The sum for two adjacent slots is convex too. It guides proposals only.
static double tax[505][505],toll;
static ll prof[505][505];
static int lowP[505],highP[505];
static void slotPrices(){
 for(int u=0;u<N;u++){
  int l=0,n=0;ll a[505];
  for(int v=0;v<N;v++)if(u!=v){
   if(isAnc(u,v)||hi[v]<=lo[u])++l;
   else if(!isAnc(v,u)&&lo[v]<hi[u])a[n++]=O[v]*PIN[u]-O[u]*PIN[v];
  }
  sort(a,a+n);
  ll *p=prof[u];p[l]=0;
  for(int k=0;k<n;++k)p[l+k+1]=p[l+k]+a[k];
  int x=lowP[u]=max(l,lo[u]),y=highP[u]=min(l+n,hi[u]);
  ll base=*min_element(p+x,p+y+1);
  for(int k=x;k<=y;k++)p[k]-=base;
 }
 for(int u=0;u<N;u++)for(int v=0;v<N;v++){
  int l=max(lowP[u],lowP[v]-1),r=min(highP[u],highP[v]-1);
  if(l>r){tax[u][v]=1e5;continue;}
  auto f=[&](int k){return prof[u][k]+prof[v][k+1];};
  while(l<r){int m=(l+r)/2;if(f(m+1)<f(m))l=m+1;else r=m;}
  tax[u][v]=INV_B*f(l);
 }
}

static void edgePrices(double t){
 alpha=.72;bPrice=.55;gammaX=.48;
 depth=4;
 for(int u=0;u<N;++u)for(int v=0;v<N;++v)
  weight[u][v]=canBeAdj(u,v)?sv(u,v)*t-.002*rv(u,v)-toll*tax[u][v]:-1e9;
 for(int pass=0;pass<depth;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(best<-10)best=0;
   if(second<-10)second=best;
   double &x=pass%2?bid[i]:res[i];
   x=.55*x+.45*(bPrice*second+(1-bPrice)*best);
  }
 }
}

static void alternatives(const State&s){
 for(int pass=0;pass<2;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6;
   for(int j=0;j<N;++j){
    if(s.pos[pass%2?i:j]==1+s.pos[pass%2?j:i])continue;
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    best=max(q,best);
   }
   if(best<-10)continue;
   double &x=pass%2?bid[i]:res[i];
   x=(x+best)*.5;
  }
 }
}
static void makeCandidates(){
 preferred.assign(N,{
 }
 );
 for(int a=0;a<N;++a){
  auto&row=preferred[a];
  for(int b=0;b<N;++b)if(canBeAdj(a,b))row.push_back(b);
  int count=min(24,int(row.size()));
  partial_sort(row.begin(),row.begin()+count,row.end(),[&](int x,int y){
   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
  }
  );
  row.resize(count);
 }
 PREF.assign((size_t)N*24,0);
 PREFN.assign(N,0);
 for(int a=0;a<N;++a){
  PREFN[a]=(int)preferred[a].size();
  copy(preferred[a].begin(),preferred[a].end(),PREF.begin()+(size_t)a*24);
 }
}
// The two halves of an agent are linked by a mandatory edge and contracted in
// Prim's algorithm. Prices still distinguish the incoming and outgoing halves.
// A one-tree adds one start and one finish arc incident to the dummy vertex.
// The projection guides proposals only. It has no role in the reported score.
struct Near{
 static constexpr int L=505,W=32;
 struct List{
  int m=0,at[W];
  float val[W];
  void add(int x,float q){
   if(m==W&&val[W-1]<=q)return;
   int t=min(m,W-1);
   while(t&&q<val[t-1])val[t]=val[t-1],at[t]=at[t-1],--t;
   at[t]=x;val[t]=q;m=min(W,m+1);
  }
 } next[L],prev[L];
 double pi[L],mu[L],p0[L],m0[L],unit;
 float cost[L][L],gap[L][L];
 int deg[L],indeg[L];
 double price(int u,int v)const{return cost[u][v]+pi[u]+mu[v];}
 double tree(bool save){
  double best[L];int parent[L],order[L];bool used[L]={};
  fill_n(deg,N+1,0);fill_n(indeg,N+1,0);
  fill_n(best,N,1e30);best[0]=0;
  int a=0;double w=0;
  for(int k=0;k<N;k++){
   order[k]=a;used[a]=true;
   w+=best[a]-pi[a]-mu[a];
   if(k){
    int b=parent[a];
    if(price(a,b)<price(b,a))++deg[a],++indeg[b];
    else ++deg[b],++indeg[a];
    if(save)for(int j=0;j<k;j++){
     int v=order[j];gap[a][v]=gap[v][a]=v==b?float(best[a]):max(float(best[a]),gap[b][v]);
    }
   }
   int h=-1;double low=1e33;
   for(int b=0;b<N;b++)if(!used[b]){
    double q=min(price(a,b),price(b,a));
    if(q<best[b])best[b]=q,parent[b]=a;
    if(best[b]<low)low=best[b],h=b;
   }
   a=h;
  }
  int x=0,y=0;
  for(int b=1;b<N;b++){
   if(price(N,b)<price(N,x))x=b;
   if(price(b,N)<price(y,N))y=b;
  }
  ++indeg[x];++deg[y];++deg[N];++indeg[N];
  if(save)for(int i=0;i<N;i++)gap[N][i]=price(N,x),gap[i][N]=price(y,N);
  return w+price(N,x)+price(y,N);
 }
 void build(const State&s,int rounds,double local,double mix){
  unit=.001+38*s.invQG;
  int lower[L],upper[L];
  for(int u=0;u<N;u++){
   lower[u]=lo[u];upper[u]=hi[u];
   for(int v:pred[u])lower[u]=max(lower[u],s.pos[v]+1);
   for(int v:succ[u])upper[u]=min(upper[u],s.pos[v]-1);
  }
  auto reach=[&](int u,int j){
   return min(1.,.18*max(0,max(lower[u]-j,j-upper[u])));
  };
  for(int u=0;u<=N;u++){
   pi[u]=mu[u]=0;
   next[u].m=prev[u].m=0;
   for(int v=0;v<=N;v++){
    double c=1e8;
    if(u==N){if(v<N&&lo[v]==0&&pred[v].empty())c=0;}
    else if(v==N){if(hi[u]+1==N&&succ[u].empty())c=0;}
    else if(canBeAdj(u,v)){
     int i=s.pos[u]+1,j=s.pos[v];
     ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
     double a=clamp((o*PIN[u]-p*O[u])*INV_B/unit,-.5,2.)+reach(u,j-(i<=j));
     double b=clamp((p*O[v]-o*PIN[v])*INV_B/unit,-.5,2.)+reach(v,i-(i>j));
     c=(-sv(u,v)*s.invQG+.002*rv(u,v))/unit+local*(min(a,b)+.45*abs(i-j)/N);
    }
    cost[u][v]=float(c);
   }
  }
  double upperBound=cost[N][s.p[0]]+cost[s.p.back()][N];
  for(int i=1;i<N;i++)upperBound+=cost[s.p[i-1]][s.p[i]];
  double high=-1e35,eta=1.1;
  for(int t=0;t<=rounds;t++){
   double w=tree(false);
   if(w>high){
    high=w;copy_n(pi,N+1,p0);copy_n(mu,N+1,m0);
   }
   int size=0;
   for(int i=0;i<N;i++)size+=(deg[i]-1)*(deg[i]-1)+(indeg[i]-1)*(indeg[i]-1);
   if(!size||w>=upperBound)break;
   double step=min(.21,eta*(upperBound-w)/size);
   for(int u=0;u<N;u++){
    pi[u]+=step*(deg[u]-1);mu[u]+=step*(indeg[u]-1);
   }
   eta*=.91;
  }
  copy_n(p0,N+1,pi);copy_n(m0,N+1,mu);
  tree(true);
  for(int u=0;u<=N;u++)for(int v=0;v<=N;v++){
   if(cost[u][v]>1e6){gap[u][v]=1e8;continue;}
   double q=price(u,v);
   float d=gap[u][v]=float(max(0.,q-gap[u][v]));
   next[u].add(v,float(d+mix*q));prev[v].add(u,float(d+mix*q));
  }
 }
};

// Units are comparable to the median single-arc search charge. This
// experiment asks which neighbours could be part of a later good route.
static constexpr int NF=28;
struct Features{float f[NF];};
struct Ranker{
 Near alpha;
 int L[505],H[505],a[505],b[505];
 double delta[505][505],unit,scale;
 double cf[NF]={};
 void update(const State&s){
  alpha.build(s,10,.55,.17);
  unit=alpha.unit;scale=1./unit;
  for(int u=0;u<N;u++){
   L[u]=lo[u];H[u]=hi[u];
   for(int t:pred[u])L[u]=max(L[u],s.pos[t]+1);
   for(int t:succ[u])H[u]=min(H[u],s.pos[t]-1);
   int i=s.pos[u];a[u]=s.at(i-1);b[u]=s.at(i+1);
   for(int j=0;j<=N;j++){
    delta[u][j]=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*INV_B*scale;
   }
  }
 }
 double current(const State&s,int u,int v){
  if(u<0||v<0)return .2;
  return ((sv(u,v)*s.invQG-.002*rv(u,v))-res[u]-bid[v])*scale;
 }
 Features measure(const State&s,int u,int v){
  int i=s.pos[u]+1,j=s.pos[v];
  double g=sv(u,v)*s.invQG*scale,r=-.002*rv(u,v)*scale;
  double x=(bid[v]+res[u])*scale;
  double d1=clamp(delta[v][i],-1.,3.),d2=clamp(delta[u][j],-1.,3.);
  auto diff=[&](int v,int k){return min(1.,.10*max(0,max(L[v]-k,k-H[v])));};
  double walk1=diff(v,i-(i>j)),walk2=diff(u,j-(i<=j));
  double z=alpha.gap[u][v],t=alpha.price(u,v);
  double shift=abs(i-j),native=double(i>j);
  double c=current(s,a[v],v),d=current(s,u,b[u]);
  double pre=min(2.,max(.0,tax[u][v]*scale));
  double alt=0;
  if(a[v]>=0&&b[v]>=0)alt=max(alt,current(s,a[v],b[v])-current(s,v,b[v]));
  if(a[u]>=0&&b[u]>=0)alt=max(alt,current(s,a[u],b[u])-current(s,a[u],u));
  double nextw=max(current(s,v,b[v]),current(s,a[u],u));
  double dv=min(1.,.10*WindowPenaltyDistance(v,i-(i>j))),du=min(1.,.10*WindowPenaltyDistance(u,j-(i<=j)));
  double q[]={g,r,x,g+r-x,min(0.,g+r-x),min(.25,z),min(1.5,z),double(z<.0001),t,c,d,min(c,d),min(d1,d2),max(d1,d2),min(walk1,walk2),max(walk1,walk2),shift/N,min(shift,48.)/48,double(shift<=10),native,pre,alt,nextw,min(dv,du),max(dv,du),min(d1+walk1,d2+walk2),min(0.,min(d1,d2)),double(shift<3)};
  static_assert(sizeof(q)==sizeof(double)*NF);
  Features ret;for(int z=0;z<NF;z++)ret.f[z]=float(q[z]);return ret;
 }
 int WindowPenaltyDistance(int v,int k){return max(0,max(lo[v]-k,k-hi[v]));}
};
// Approximate position marginals on a sparse directed factor graph.
// A left message includes incoming links, a right message outgoing links.
// Feeding left only into left (and right into right) excludes the join
// being evaluated. The two messages meet at neighbouring positions.
// Row and column scalings make popular successors compete for capacity.
struct Beliefs{
 static constexpr int R=32,H=40;
 struct Row{float x[R];};
 struct Join{float p;int v;};
 Join e[505][H];
 int d[505];
 Row prior[505],left[505],right[505],incoming[505],outgoing[505];
 float a[505],b[505],x[505],y[505],ranked[505][505];
 double unit=0,spent=0;int runs=0,mode=0;
 static void update(Row&to,const Row&from,const Row&p,float mix){
  float tot=0;
  for(int h=0;h<R;h++)tot+=p.x[h]*(from.x[h]+.001f);
  float m=mix/tot;
  for(int h=0;h<R;h++)to.x[h]=(1.f-mix)*to.x[h]+p.x[h]*(from.x[h]+.001f)*m;
 }
 static float dot(const Row&l,const Row&r,float shift){
  float z=0,g=0;
  for(int h=0;h<R;h++)z+=l.x[h]*r.x[h];
  for(int h=1;h<R;h++)g+=l.x[h-1]*r.x[h];
  return z+shift*(g-z)+.00003f;
 }
 void compute(const State&s,int plan){
  auto t=elapsed();
  unit=.001+38*min(.01,s.invQG);
  double temp=unit*(plan&1?.062:plan&2?.166:.103);
  float shift=min(1.,double(R)/N);
  int depth=plan&4?1:plan&8?8:4;
  for(int u=0;u<N;u++){
   int i=s.pos[u],low=lo[u],high=hi[u];
   if(!(plan&16)){
    for(int v:pred[u])low=max(low,s.pos[v]+1);
    for(int v:succ[u])high=min(high,s.pos[v]-1);
   }
   Row& p=prior[u];float peak=-1e30f,tot=0;
   for(int h=0;h<R;h++){
    int k=(2*h+1)*N/(2*R);
    int j=k+(k>i);
    double bill=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*INV_B;
    double dis=max({low-k,k-high,0});
    double walk=double(abs(i-k))/N;
    double val=(plan&32?.35:plan&64?1.45:.80)*bill+unit*((plan&128?0.:plan&256?2.42:.72)*walk+.044*dis);
    p.x[h]=float(-val/temp);peak=max(peak,p.x[h]);
   }
   for(float&v:p.x)tot+=v=expf(max(-16.f,v-peak));
   for(float&v:p.x)v/=tot;
   left[u]=right[u]=p;
   a[u]=b[u]=1;
   Join q[505];int n=0;
   for(int v=0;v<N;v++){
    ranked[u][v]=-22.f;
    if(weight[u][v]<-99.)continue;
    double raw=sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v];
    double g=raw-.10*tax[u][v]-.28*unit*abs(i+1-s.pos[v])/N;
    q[n++]={float(g/temp),v};
   }
   int count=d[u]=min(H,n);
   if(n>H)nth_element(q,q+H,q+n,[](auto l,auto r){return l.p>r.p;});
   for(int i0=0;i0<count;i0++){
    int v=q[i0].v;
    double raw=sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v];
    double bias=(plan&512)&&s.pos[v]==i+1?.15*unit:0.;
    e[u][i0]={float(exp(clamp((raw-bias)/temp,-14.,7.))),v};
   }
  }
  for(int iter=0;iter<=depth;iter++){
   for(int u=0;u<N;u++)x[u]=y[u]=.0004f,incoming[u]=outgoing[u]=Row{};
   for(int u=0;u<N;u++)for(int j=0;j<d[u];j++){
    auto [p,v]=e[u][j];
    float w=p*dot(left[u],right[v],shift);
    x[u]+=b[v]*w;y[v]+=a[u]*w;
    if(iter==depth){
     ranked[u][v]=logf(w*a[u]*b[v]);
     continue;
    }
    float c=p*a[u],f=p*b[v];
    for(int h=0;h<R;h++){
     incoming[v].x[h]+=c*left[u].x[h];
     outgoing[u].x[h]+=f*right[v].x[h];
    }
   }
   for(int u=0;u<N;u++){
    if(!(plan&1024)){
     a[u]=clamp(sqrtf(a[u]/x[u]),.003f,400.f);
     b[u]=clamp(sqrtf(b[u]/y[u]),.003f,400.f);
    }
    if(plan&2048)continue;
    Row&l=incoming[u];Row&r=outgoing[u];
    for(int h=R-1;h;h--){
     l.x[h]+=shift*(l.x[h-1]-l.x[h]);
     r.x[R-h-1]+=shift*(r.x[R-h]-r.x[R-h-1]);
    }
    update(left[u],l,prior[u],.64f);
    update(right[u],r,prior[u],.64f);
   }
  }
  spent+=elapsed()-t;++runs;
 }
} belief;

static int learnRank(){
 vector<int>target(N);for(int&i:target)i=readInt()-1;
 State t;t.init(target);
 if(!validOrder(target))abort();
 static Ranker r;
 RNG rng(298713+N);
 FILE*out=fopen(getenv("SAVE"),"wb");
 const char*params=getenv("COEF");
 bool train=!params[0];
 for(int i=0;!train&&i<NF;i++){char*end=nullptr;r.cf[i]=strtod(params,&end);if(params==end)abort();params=end;}
 toll=.15;slotPrices();
 for(int h=0;h<5;h++){
  vector<int>order(N);for(int&i:order)i=readInt()-1;
  if(!validOrder(order))abort();
  State s;s.init(order);fill_n(res,N,0.);fill_n(bid,N,0.);
  edgePrices(s.invQG);alternatives(s);r.update(s);
  int m=0,total=0;
  static constexpr int models=7+26;
  int chosen[models][4]={};
  static float scores[13][505][505];
  int step=0;
  for(int plan:{0,1,2,4,8,16,32,64,128,256,512,1024,2048}){
   belief.compute(s,plan);
   memcpy(scores[step++],belief.ranked,sizeof(belief.ranked));
  }
  for(int u=0;u<N;u++){
   int y=t.at(t.pos[u]+1),c=s.at(s.pos[u]+1);if(y<0||y==c)continue;
   int rank[models]={},z=0;
   Features x[505];double val[505][models],label[505],weights[505];
   for(int v=0;v<N;v++){
    if(v==c||!canBeAdj(u,v))continue;
    auto&w=x[z];w=r.measure(s,u,v);auto f=w.f;
    double*row=val[z];row[0]=f[0]+f[1];
    row[1]=(weight[u][v]-.72*bid[v])/r.unit;row[2]=-r.alpha.gap[u][v]-.17*r.alpha.price(u,v);
    row[3]=f[3]-.42*f[9]-.6*f[25]-.25*f[16];
    row[4]=-f[8];row[5]=0.;
    for(int k=0;k<NF;k++)row[5]+=f[k]*r.cf[k];
    row[6]=f[3]-.42*f[9]-.6*f[25]-.12*f[16]-.19*f[17]+.14*f[18]-.24*f[15];
    for(int it=0;it<step;it++){
     row[7+2*it]=scores[it][u][v];
     row[8+2*it]=.7*row[5]+.3*max(-9.f,scores[it][u][v]);
    }
    label[z]=v==y;if(v==y)m=z;
    ++z;
   }
   if(!z||!label[m])abort();
   for(int k=0;k<models;k++){
    int p=0;for(int i=0;i<z;i++)p+=val[i][k]>val[m][k];
    int id=0;for(int a:{1,5,12,24})chosen[k][id++]+=p<a;
   }
   ++total;
   if(!train)continue;
   // Always keep the best-looking proposals and sample the rest,
   // independent of the held-out final path. Give sampled rows a weight.
   float cut[505];for(int i=0;i<z;i++)cut[i]=float(val[i][3]);
   int keep=min(10,z);nth_element(cut,cut+keep-1,cut+z,greater<float>());
   int q=0;for(int i=0;i<z;i++){
    bool near=float(val[i][3])>=cut[keep-1],include=near||!rng.range(18);
    weights[i]=(include||i==m)?(near?1.:18.):0;
    if(i==m)weights[i]=1.;
    q+=weights[i]>0;
   }
   fwrite(&q,sizeof(int),1,out);
   auto emit=[&](int i){float d=weights[i];fwrite(&d,4,1,out);fwrite(&x[i],sizeof(Features),1,out);};
   emit(m);for(int i=0;i<z;i++)if(i!=m&&weights[i])emit(i);
  }
  printf("%d %d",h,total);for(auto&k:chosen)for(int p:k)printf(" %d",p);puts("");
 }
 fclose(out);return 0;
}

int main(){
 T_START=chrono::steady_clock::now();
 CPU_START=clock();
 CPU_BUDGET=getenv("ROUTE_TL")==nullptr;
 const double TL=atof(envs("ROUTE_TL","4.75"));
 RNG rng(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);
 readAll();
 N=(int)readInt();
 L0=readInt();
 B=readInt();
 Qv.resize(N);
 O.resize(N);
 PIN.resize(N);
 POUT.resize(N);
 Qsum=0;
 for(int i=0;i<N;i++){
  Qv[i]=readReal();
  O[i]=readInt();
  PIN[i]=readInt();
  POUT[i]=readInt();
  Qsum+=Qv[i];anchorCost+=PIN[i]*L0+O[i]*POUT[i];
 }
 SR.assign((size_t)N*N,0);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]|=min(readMilli(),1000u)<<17;
 int M=(int)readInt();
 succ.assign(N,{
 }
 );
 pred.assign(N,{
 }
 );
 for(int e=0;e<M;e++){
  int u=(int)readInt()-1,v=(int)readInt()-1;
  succ[u].push_back(v);
  pred[v].push_back(u);
 }
 lo.resize(N);
 hi.resize(N);
 for(int i=0;i<N;i++){
  lo[i]=(int)readInt()-1;
  hi[i]=(int)readInt()-1;
 }
 U=Qsum+100.0*(N-1);
 INV_B=1.0/(double)B;
 propagateWindows();
 for(int i=0;i<N;i++)data0[i]={int(O[i]),int(PIN[i]),int16_t(lo[i]),int16_t(hi[i])};
 return learnRank();
}
