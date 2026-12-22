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
// Approximate occupancy at each position. Each window is a probability
// distribution. Its mass pays a price for competing for a crowded slot,
// for expected out-of-order pairs and for displacement from cheap slots.
// Supply the resulting uncertainty as an input to the edge predictor.
struct Calendar{
 static constexpr int K=24;
 using Row=array<float,K>;
 double unit,r,center[505],spread[505],slots[505][505],mass[505][505];
 double edge[505][505],d[505],a[505];
 double gap(int u,int v)const{
  return abs(center[u]+1.-center[v])/sqrt(1.+spread[u]+spread[v]);
 }
 void prepare(){
  double maxG=0;
  for(int u=0;u<N;u++){
   double best=0;
   for(int v=0;v<N;v++)if(weight[u][v]>-100.)best=max(best,sv(u,v));
   maxG+=best;
  }
  r=1./max(1.,Qsum+.917*maxG);unit=.001+38.*min(.01,r);
  double rent[505]={},use[505];
  for(int t=0;t<6;t++){
   fill_n(use,N,0.);
   for(int u=0;u<N;u++){
    auto *b=mass[u];
    int l=lowP[u],h=highP[u];
    double best=-1.e100;
    for(int j=l;j<=h;j++){
     double debt=0.;
     if(t){
      for(int x:pred[u])debt+=1.-slots[x][j];
      for(int x:succ[u])debt+=slots[x][j+1];
     }
     b[j]=-2.65*prof[u][j]*INV_B/unit-2.0*debt-rent[j];
     best=max(best,b[j]);
    }
    double z=0;
    for(int j=l;j<=h;j++)z+=b[j]=exp(max(-28.,b[j]-best));
    for(int j=l;j<=h;j++)use[j]+=b[j]/=z;
   }
   for(int j=0;j<N;j++)rent[j]+=.66*log(.005+use[j]);
   for(int u=0;u<N;u++){
    double avg=0,avg2=0;
    for(int j=0;j<N;j++){
     slots[u][j+1]=slots[u][j]+mass[u][j];
     avg+=j*mass[u][j];avg2+=j*j*mass[u][j];
    }
    center[u]=avg;spread[u]=max(0.,avg2-avg*avg);
   }
  }
  for(int u=0;u<N;u++){
   d[u]=a[u]=1;
   for(int v=0;v<N;v++){
    edge[u][v]=0;
    if(weight[u][v]<-100.)continue;
    double x=(sv(u,v)*r-.002*rv(u,v)-res[u]-bid[v]-.19*tax[u][v])/unit;
    edge[u][v]=exp(clamp(x*14.-.47*gap(u,v),-24.,14.));
   }
  }
  // A unit of outgoing and incoming probability per agent, with
  // a little mass left unallocated at both ends of the open path.
  for(int i=0;i<6;i++){
   for(int u=0;u<N;u++){
    double z=.0005;
    for(int v=0;v<N;v++)z+=edge[u][v]*a[v];
    d[u]=1./z;
   }
   double z[505];fill_n(z,N,.0005);
   for(int u=0;u<N;u++)for(int v=0;v<N;v++)z[v]+=edge[u][v]*d[u];
   for(int v=0;v<N;v++)a[v]=1./z[v];
  }
 }
 Row describe(int u,int v)const{
  double g=sv(u,v)*r/unit,e=-.002*rv(u,v)/unit;
  double x=g+e-(res[u]+bid[v])/unit,y=min(1.5,tax[u][v]/unit);
  double z=min(6.,gap(u,v)),delta=(center[v]-1-center[u])/N;
  double w=hi[u]-lo[u]+1,h=hi[v]-lo[v]+1;
  double p=clamp(edge[u][v]*d[u]*a[v],1e-11,.999999);
  double s=sqrt(spread[u]+spread[v]+1.)/N;
  double b=min(1.,abs(delta));
  double t[ ]={1.,g,e,x,min(.0,x),max(0.,x-.12),y,sqrt(y),z,z*z*.1,delta,b,
   min(w,h)/N,max(w,h)/N,sqrt(min(w,h)/N),s,(h-w)/N,log(p),p,sqrt(p),-log(1.-p),double(isAnc(v,u)),x*z,x*s};
  static_assert(sizeof(t)==K*sizeof(double));
  Row q;for(int i=0;i<K;i++)q[i]=float(t[i]);return q;
 }
};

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

struct Marginals{
 float p[505][505];
 double cut(int i,int j)const{
  return clamp(double(exclusion.change[i][j])/Exclusion::scale,-.46,.9);
 }
 void prepare(Calendar&c,bool fitted){
  c.prepare();
  static constexpr double w[Calendar::K]={-1.8319432,0.17749898,-0.21911044,-0.416854,-2.5525501,0.41011205,-1.7329466,-1.6434024,0.78913289,-6.1085592,0.0082294123,-2.682303,-0.67413209,0.2479025,1.0860938,3.4955096,0.0043030831,0.87597756,-2.92076,4.0758953,0.73000931,0.92285502,-1.0013323,24.156985};
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-100.){
   auto r=c.describe(u,v);
   double a=0.;
   for(int k=0;k<Calendar::K;k++)a+=w[k]*r[k];
   p[u][v]=max(1.e-12,1./(1.+exp(-a)));
  }
  exclusion.run(c,p,fitted);
  blockFee.prepare();
 }
 Calendar::Row features(const Calendar&c,int a,int b)const{
  double prior=p[a][b],l=log((prior+1e-9)/(1.000000001-prior));
  double d=cut(a,b),r0=cut(a,exclusion.row[a]),r1=cut(exclusion.col[b],b);
  double x=(sv(a,b)*c.r-.002*rv(a,b)-res[a]-bid[b])/c.unit;
  double fee=0,amount=0,room=0,rel=0;
  if(prior>.00015||d<.25){
   auto w=blockFee(a,b);
   fee=min(1.,w.price*INV_B/c.unit);amount=min(.5,w.card*INV_B/c.unit);
   room=min(1.,(abs(c.center[a]-w.pref)+abs(c.center[b]-1-w.pref))/N);
   rel=1.;
  }
  double gap=min(5.,c.gap(a,b)),v=min(1.,tax[a][b]/c.unit);
  double t[]={1.,l,prior,sqrt(prior),d,min(d,0.),max(0.,d-.086),double(exclusion.row[a]==b),
  r0+r1,max(r0,r1),min(.12,d)*l,x,gap,v,sqrt(v),rel,fee,amount,sqrt(fee),fee*x,room,
  (O[a]*PIN[b]-O[b]*PIN[a])*INV_B/c.unit,log1p(100.*max(0.,d)),prior*fee};
  static_assert(sizeof(t)==Calendar::K*sizeof(double));
  Calendar::Row y;for(int j=0;j<Calendar::K;j++)y[j]=t[j];return y;
 }
} marginals;

static int collectData(){
 int m=readInt(),n=0;
 static int used[505][505];
 for(int z=0;z<m;z++){
  vector<int>p(N);
  for(int&x:p)x=readInt()-1;
  if(!validOrder(p)||fullCost(p)>B)abort();
  for(int i=1;i<N;i++)used[p[i-1]][p[i]]++;
 }
 if(m<8)abort();
 double maxRowS=0;
 for(int i=0;i<N;i++){
  double value=0;
  for(int j=0;j<N;j++)value=max(value,sv(i,j));
  maxRowS+=value;
 }
 QG_EST=max(1.,Qsum+.7*maxRowS);
 toll=.15;slotPrices();edgePrices(1./QG_EST);
 static Calendar cal;
 double t=elapsed();
 marginals.prepare(cal,false);
 FILE *data=fopen(getenv("FEATURE_PATH"),"wb");if(!data)abort();
 RNG sample(172863+N*427);
 int positives=0;
 for(int u=0;u<N;u++){
  for(int v=0;v<N;v++){
   if(weight[u][v]<-100.){
    if(used[u][v])abort();
    continue;
   }
   float target=float(used[u][v])/m;
   double p=marginals.p[u][v];
   int div=(target>0||p>.0015||!getenv("SLIM"))?1:p>.000015?7:77;
   if(div>1&&sample.range(div))continue;
   auto x=marginals.features(cal,u,v);
   for(float r:x)if(!isfinite(r))abort();
   float meta[4]={target,float(div),float(u),float(v)};
   if(fwrite(meta,sizeof(meta),1,data)!=1||fwrite(&x,sizeof(x),1,data)!=1)abort();
   n++;positives+=used[u][v];
  }
 }
 if(fclose(data)||positives!=m*(N-1))abort();
 printf("%d %d %.6f\n",n,positives,elapsed()-t);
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
 return collectData();
}
