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

HX
// Each layer is bracketed by the union and the intersection of two elite
// prefix sets. Their common chains are indivisible jobs. State dominance
// uses the exact token count of a given prefix set and the same last job.
struct Interlace {
 using U64=uint64_t;
 static constexpr int M=505,W=3072,H=1<<19;
 struct Map{
  U64 d[8]={};
  void mark(int u){d[u>>6]|=1ULL<<(u&63);}
  bool at(int u)const{return d[u>>6]>>(u&63)&1ULL;}
 };
 struct Block{int first,last,lo,hi,len,idx;ll o,p;
  Map required;
  double baseO,baseP,in,out;
 } job[M];
 struct Line{Map done;ll o,p;int last,tm;U64 key;double value;};
 struct To{double value,rank;int father,item,other;U64 key;};
 struct Back{short who,prev;} parent[M][W];
 int hash[H],marked[H]={},serial=0;
 int owner[M],a[M],b[M],words,n,plan=0,width=256;
 U64 salts[M];
 double inv;
 vector<To> cand;
 Line line[2][W];
 long long generated=0,kept=0,full=0,conflicts=0;
 int delta=0,improved=0,total=0;
 double edge(int x,int y)const{return sv(x,y)*inv-.002*rv(x,y);}
 bool agrees(const Map&x,const Map&y)const{
  for(int i=0;i<words;i++)if(x.d[i]!=y.d[i])return false;
  return true;
 }
 bool ready(const Map&x,const Map&z)const{
  for(int i=0;i<words;i++)if(z.d[i]&~x.d[i])return false;
  return true;
 }
 void arrange(const State&s,const State&v,RNG&r){
  n=0;inv=s.invQG;
  for(int i=0,j;i<N;i=j){
   j=i+1;
   while(j<N&&v.pos[s.p[j]]==v.pos[s.p[j-1]]+1&&(!(plan&4)||r.range(14)))++j;
   int k=n++;a[k]=k;
   auto &x=job[k];x={};x.first=s.p[i];x.last=s.p[j-1];x.len=j-i;x.lo=0;x.hi=N-x.len;x.idx=i;
   x.o=s.PO[j]-s.PO[i];x.p=s.PP[j]-s.PP[i];
   int z=v.pos[x.first];
   x.baseO=.5*(s.PO[i]+v.PO[z]);x.baseP=.5*(s.PP[i]+v.PP[z]);
   x.in=.5*(edge(s.at(i-1),x.first)+edge(v.at(z-1),x.first));
   x.out=.5*(edge(x.last,s.at(j))+edge(x.last,v.at(z+x.len)));
   for(int h=i;h<j;h++){
    int u=s.p[h];owner[u]=k;
    x.lo=max(x.lo,lo[u]+i-h);x.hi=min(x.hi,hi[u]+i-h);
   }
   salts[k]=r.next();
  }
  words=(n+63)/64;
  for(int i=0,t=0;i<n;i++){b[i]=owner[v.p[t]];t+=job[b[i]].len;}
  for(int u=0;u<N;u++)for(int v:succ[u])if(owner[u]!=owner[v])job[owner[v]].required.mark(owner[u]);
  job[n]={};job[n].last=-1;
 }
 bool combine(const State&s,const State&v,RNG&r,State&best,double stop){
  arrange(s,v,r);++total;
  Line*now=line[0],*then=line[1];now[0]={};now[0].last=n;
  int size=1;
  Map first{},second{},allowed{},forced{};
  double ss=.001+38*min(.01,inv);
  for(int t=0;t<n;t++){
   if(!(t&7)&&elapsed()>stop)return false;
   first.mark(a[t]);second.mark(b[t]);
   int loose=min(n,t+1+(plan&1?1:plan&2?3:0));
   for(int i=t;i<loose;i++)allowed.mark(a[i]),allowed.mark(b[i]);
   for(int w=0;w<words;w++)forced.d[w]=first.d[w]&second.d[w];
   if(plan&8){forced={};int lim=t-(plan&2?3:1);for(int i=0;i<=lim;i++)if(second.at(a[i]))forced.mark(a[i]);}
   ++serial;cand.clear();
   for(int h=0;h<size;h++){
    auto &path=now[h];
    int must=-1;
    for(int w=0;w<words;w++){
     U64 m=forced.d[w]&~path.done.d[w];
     if(m){if(must!=-1||(m&(m-1))){must=-2;break;}must=(w<<6)+__builtin_ctzll(m);}
    }
    if(must==-2)continue;
    for(int w=0;w<words;w++){
     U64 m=allowed.d[w]&~path.done.d[w];
     if(must>=0)m=w==(must>>6)?1ULL<<(must&63):0;
     while(m){
      int j=64*w+__builtin_ctzll(m);m&=m-1;
      auto &x=job[j];
      if(path.tm<x.lo||path.tm>x.hi||!ready(path.done,x.required))continue;
      auto &p=job[path.last];
      double e=edge(p.last,x.first);
      double diff=.5*((path.o-x.baseO)*x.p-(path.p-x.baseP)*x.o)*INV_B;
      double raw=path.value+e-diff-.5*(p.out+x.in);
      if(t==n-1)raw-=.5*x.out;
      U64 id=path.key^(salts[j]*0x9e3779b9ULL);
      int slot=int(id>>(64-19)),idx=-1;
      if(marked[slot]!=serial)marked[slot]=serial,hash[slot]=-1;
      for(int z=hash[slot];z>=0;z=cand[z].other)if(cand[z].key==id&&cand[z].item==j&&agrees(now[cand[z].father].done,path.done)){idx=z;break;}
      ++generated;
      if(idx>=0&&cand[idx].value>=raw)continue;
      if(idx<0){
       idx=cand.size();cand.push_back({0,0,0,j,hash[slot],id});hash[slot]=idx;
      }
      auto &q=cand[idx];q.value=raw;q.father=h;
      double boost=(plan&16)&&t+1<n?(j==a[t]||j==b[t]?.055*ss:0.):0.;
      q.rank=raw+boost+((plan&32)&&t+1<n?.025*ss*r.uni():0.);
     }
    }
   }
   if(cand.empty())return false;
   auto cmp=[](const To&x,const To&y){return x.rank>y.rank;};
   int len=min(int(cand.size()),width);
   if(len<int(cand.size()))nth_element(cand.begin(),cand.begin()+len,cand.end(),cmp);
   if(t+1==n){sort(cand.begin(),cand.begin()+len,cmp);len=min(len,24);}
   for(int h=0;h<len;h++){
    auto &q=cand[h];int j=q.item;auto &x=job[j];auto &p=then[h];p=now[q.father];
    p.done.mark(j);p.key^=salts[j];p.last=j;p.tm+=x.len;p.o+=x.o;p.p+=x.p;p.value=q.value;
    parent[t][h]={(short)j,(short)q.father};
   }
   kept+=len;swap(then,now);size=len;
  }
  ++full;bool changed=false;
  for(int h=0;h<size;h++){
   vector<int>tmp(N);
   int j=h,k=N;
   for(int t=n-1;t>=0;t--){
    auto q=parent[t][j];auto &x=job[q.who];k-=x.len;copy_n(s.p.begin()+x.idx,x.len,tmp.begin()+k);j=q.prev;
   }
   if(k||!validOrder(tmp))abort();
   State state;state.init(tmp);
   double exact=(state.G-(s.G+v.G)*.5)*inv-.002*(state.E-(s.E+v.E)*.5)-
    (state.cost-(s.cost+v.cost)*.5)*INV_B;
   if(abs(now[h].value-exact)>1.e-8)abort();
   if(state.cost<=B&&state.F()>best.F()+1.e-12){
    changed=true;
    for(int i=1;i<N;i++)delta+=(best.at(best.pos[tmp[i-1]]+1)!=tmp[i]);
    best=state;
   }
  }
  improved+=changed;return changed;
 }
} interlace;

int checkMerge(){
 vector<int>a(N),b(N);
 for(int&x:a)x=readInt()-1;for(int&x:b)x=readInt()-1;
 if(!validOrder(a)||!validOrder(b))return 1;
 State first,second;first.init(a);second.init(b);
 State base=first.F()>second.F()?first:second;
 RNG r(773190173);
 auto points=[](State&s){return 100.*exp(s.F())/U;};
 auto &p=interlace;
 for(int method:{0,1,2,3,4,5,6,7}){
  State best=base;
  p.plan=(int[]){0,1,8,9,4,25,10,0}[method];
  p.width=method==7?1024:256;
  p.generated=p.kept=p.full=p.delta=0;
  double t0=elapsed();p.combine(first,second,r,best,t0+.195);
  printf("%d %d %d %lld %lld %.6f %.10f %.10f %.10f %.10f %d\n",method,p.n,p.full,p.generated,p.kept,elapsed()-t0,points(first),points(second),points(base),points(best),p.delta);
 }
 return 0;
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
 return checkMerge();
}
