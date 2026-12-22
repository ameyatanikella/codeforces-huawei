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
  gain=risk=0;change=0;prepValues();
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
// Summaries for every split of the variable component of a two-cycle cover.
// A fragment contains exactly the positions marked in its set. For A then B,
// any predecessor of a node in A located in B invalidates the concatenation.
struct Segment{
 int len,early,late;
 ll o,p,cost;
 Bits set[8],need[8];
};
Segment pre[L],suf[L],before,after;
ll sums[L];
int indexSeg[L],flex;
bool insertBlock;
void prepValues(){
 sums[0]=0;
 for(int i=0;i<N;i++)sums[i+1]=sums[i]+s->PO[i]*PIN[s->p[i]];
}
void span(Segment&a,int i,int j)const{
 if(i==j){
  a.len=0;a.early=-999;a.late=999;a.cost=a.o=a.p=0;
  return;
 }
 a.len=j-i;
 int t=31-__builtin_clz((unsigned)(j-i));
 const auto&x=table[t][i];const auto&y=table[t][j-(1<<t)];
 a.early=i+max(x.early,y.early);a.late=i+min(x.late,y.late);
 a.o=s->PO[j]-s->PO[i];a.p=s->PP[j]-s->PP[i];
 a.cost=sums[j]-sums[i]-s->PO[i]*a.p;
 if(arcs)for(int w=0;w<words;w++){
  a.set[w]=first[j][w]^first[i][w];
  a.need[w]=x.pre[w]|y.pre[w];
 }
}
void linkParts(Segment&z,const Segment&a,const Segment&b)const{
 if(!a.len){z=b;return;}
 if(!b.len){z=a;return;}
 z.early=max(a.early,b.early-a.len);z.late=min(a.late,b.late-a.len);
 z.cost=a.cost+b.cost+a.o*b.p;
 z.o=a.o+b.o;z.p=a.p+b.p;z.len=a.len+b.len;
 if(arcs)for(int w=0;w<words;w++){
  if(a.need[w]&b.set[w])z.early=2000;
  z.need[w]=a.need[w]|b.need[w];z.set[w]=a.set[w]|b.set[w];
 }
}
void range(Segment&z,int x,int stop)const{
 span(z,0,0);
 while(x!=stop){
  int a=to[x],b=right[a];Segment t{};
  span(t,a,b);linkParts(z,z,t);x=b;
 }
}
// blocks in the other component are indexed by their ending cut, including a
// boundary at the dummy. Identify membership from the current component labels.
void prepareSplit(int x,const int*part){
 insertBlock=part[x]!=part[0];
 int start=0,ends[L];
 if(insertBlock){
  int i=to[x],j=right[i];Segment rest{};
  span(before,i,j);range(rest,j,x);
  linkParts(before,before,rest);
 }else{
  range(before,0,x);range(after,x,back[N]);
  start=right[0];while(part[start]==part[x])start=right[start];
 }
 flex=0;int v=start;
 span(pre[0],0,0);
 do{
  if(to[v]==N)break;
  int i=to[v],j=right[i];Segment t{};span(t,i,j);
  indexSeg[j]=flex;ends[flex]=j;
  linkParts(pre[flex+1],pre[flex],t);
  v=j;++flex;
 }while(v!=start);
 span(suf[flex],0,0);
 for(int k=flex;k--;){
  int e=ends[k];Segment t{};
  span(t,left[e],e);linkParts(suf[k],t,suf[k+1]);
 }
}
// Once prepared, each alternative needs a pair of range lookups and at most
// five constant-size joins. y has not yet participated in the exchange.
int splice(int y){
 Segment a{},b{},t{};
 if(!y){span(a,0,0);b=pre[flex];}
 else{
  int h=y>>6;Bits v=marks[h]&(~0ULL<<(y&63));
  if(!v){do v=marks[++h];while(!v);}
  int e=h*64+__builtin_ctzll(v),k=indexSeg[e];
  span(t,left[e],y);linkParts(a,pre[k],t);
  span(t,y,e);linkParts(b,t,suf[k+1]);
 }
 if(insertBlock){
  linkParts(t,a,before);linkParts(t,t,b);
 }else{
  linkParts(t,before,b);linkParts(t,t,a);linkParts(t,t,after);
 }
 if(t.early>0||t.late<0||t.len!=N)return 2;
 change=t.cost-sums[N];
 return s->cost+change>B?4:0;
}

};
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

// Directed alternating chains. A hole in the outgoing matching is provisionally
// closed to the first head. The opposite orientation holds a hole in the incoming
// matching instead. Each extension is reversible, even for a disconnected cover.
struct Exchange{
 static constexpr int L=505;
 Cover c;Near q;
 int part[L],marks[L],ticks=0,used[L],limit,repair=2,degree=10,depth=21;
 double expected,threshold,margin=.46,fee=.18;
 vector<int> proposed;
 RNG *gen;
 int kind,order,from=0;
 struct Stats{
  long long starts=0,steps=0,closed=0,multi=0,checks=0,legal=0,patched=0,elite=0;
  int wins[4]={},longest=0;
 } stats;
 void init(const State&s,RNG&r,double cut=1.e-12){
  gen=&r;c.init(s);threshold=expected=cut;proposed.clear();kind=order=0;
 }
 int group(int x)const{
  int i=x>>6;uint64_t h=c.marks[i]&(~0ULL<<(x&63));
  if(!h){do h=c.marks[++i];while(!h);}
  return part[i*64+__builtin_ctzll(h)];
 }
 int label(){
  int k=0;
  for(int i=0;;i=c.right[i]){
   part[i]=-1;
   if(i==N)break;
  }
  for(int i=0;;i=c.right[i]){
   if(part[i]<0){
    int j=i;
    do{
     part[j]=k;j=c.next(j);
    }while(j!=i);
    ++k;
   }
   if(i==N)break;
  }
  return k;
 }
 double raw()const{
  return (c.gain*.001*c.s->invQG-c.risk*.000002)/q.unit;
 }
 void test(int type){
  ++stats.checks;
  if(c.evaluate())return;
  ++stats.legal;
  if(type>=2)++stats.patched;
  double d=c.improvement();
  if(d>expected&&!recent(*c.s)){
   expected=d;proposed=c.path();kind=type;
   order=c.edges-(c.to[0]==0)-(c.to[N]==N);
  }
 }
 struct Pair{int i,j;double key;};
 // Join subtours with new alternating cycles. Use a cross-component pair
 // of tails. Exchanging their destinations reduces the cycle count by one.
 void patch(int count,int trials,int type){
  Pair best[10];int n=0;
  auto consider=[&](int x,int y){
   if(group(x)==group(y))return;
   int a=c.out[x],b=c.out[y],v=c.in[c.to[x]],w=c.in[c.to[y]];
   if(q.cost[a][w]>1e6||q.cost[b][v]>1e6)return;
   double u=min(4.f,q.cost[a][v])+min(4.f,q.cost[b][w])-q.cost[a][w]-q.cost[b][v];
   if(n>=trials&&u<=best[n-1].key)return;
   if(x>y)swap(x,y);
   for(int k=0;k<n;k++)if(best[k].i==x&&best[k].j==y)return;
   int k=min(n,trials-1);
   while(k&&best[k-1].key<u)best[k]=best[k-1],--k;
   best[k]={x,y,u};n=min(trials,n+1);
  };
  for(int x=0;;x=c.right[x]){
   int u=c.out[x],v=c.in[c.to[x]];
   auto&list=q.next[u];auto&back=q.prev[v];
   for(int j=0;j<min(5,list.m);j++)consider(x,c.back[c.head(list.at[j])]);
   for(int j=0;j<min(4,back.m);j++)consider(x,c.tail(back.at[j]));
   if(x)consider(x,x-1);
   if(x<N)consider(x,x+1);
   if(x==N)break;
  }
  for(int k=0;k<n;k++){
   auto a=best[k];
   c.toggle(a.i,a.j);
   if(count==2)test(type);
   else{
    int now=label();
    if(now==count-1)patch(now,now>2?1:3,type);
   }
   c.toggle(a.i,a.j);
  }
 }
 bool commit(State&s){
  if(proposed.empty())return false;
  if(!validOrder(proposed)||fullCost(proposed)>B)return false;
  double d=scoreF(proposed)-s.F();
  if(d<=threshold||abs(d-expected)>1.e-9)return false;
  ++stats.wins[kind];stats.longest=max(stats.longest,order);
  s.init(proposed);
  return true;
 }

 // A chain can be grown in either direction. Each link selects an untouched
 // cut y. Its exposed end becomes the next open end. The other end of the
 // alternating chain stays fixed. The cover can contain several cycles.
 double kick=.21,prob=.05,credit=.78;
 int mode=0;
 // Prices of a temporary closing link can be recovered if it is
 // displaced again. No price enters the test of a finished order.
 double deficit(int u,int v)const{
  return min(1.35,double(q.gap[u][v]));
 }
 bool chain(int root,bool rev){
  int point[L],undo[L];int n=1;point[0]=root;used[root]=1;
  int hole=root,partCount=label();
  double heat=kick*(.3+gen->uni()*1.5),cut=margin*(.45+gen->uni());
  int flips=0;double bestSeen=-1e10;
  ++stats.starts;
  while(n<min(N+1,depth)){
   int u=c.out[hole],v=c.in[c.to[hole]];
   int pick=-1;double key=-1e35,quality=0;
   ++ticks;
   bool must=partCount==2;
   if(must)c.prepareSplit(hole,part);
   auto offer=[&](int y,bool last){
    if(used[y]||marks[y]==ticks)return;
    marks[y]=ticks;
    bool merge=partCount>1&&group(y)!=part[hole];
    if(partCount>2&&!merge)return;
    if(must&&!merge&&(!(mode&8)||gen->range(5)))return;
    int a=c.out[y],b=c.in[y];
    if(q.cost[u][b]>1e6&&q.cost[a][v]>1e6)return;
    double forward=q.price(u,b),backward=q.price(a,v);
    double z=rev?backward:forward;
    double g=q.price(a,b)-z;
    double base=g-fee*(rev?q.gap[a][v]:q.gap[u][b]);
    if(merge&&must){
     int ok=c.splice(y);
     ++stats.closed;++stats.checks;
     if(ok&&!(mode&16))return;
     c.toggle(hole,y);
     if(!ok){
      ++stats.legal;
      double gain=raw()-c.change*INV_B/q.unit;
      if(gain*q.unit>expected){
       double d=c.improvement();
       if(d>expected&&!recent(*c.s)){
        expected=d;proposed=c.path();kind=0;
        order=c.edges-(c.to[0]==0)-(c.to[N]==N);
       }
      }
      double l=deficit(u,b),r=deficit(a,v);
      double refund=(mode&2)?max(l,r):(rev?l:r);
      base=gain+credit*refund;
      if(mode&4)base+=.18*max(l,r)-.11*min(l,r);
     }else{
      if(!(mode&16)||ok==1){c.toggle(hole,y);return;}
      base=-.25+(mode&4?.85:.32)*clamp(base,-1.,0.);
     }
     c.toggle(hole,y);
    }else{
     if(last)return;
     if(!merge&&partCount>1)base-=.35;
    }
    double score=base+heat*gen->uni();
    if(score>key)key=score,pick=y,quality=base;
   };
   auto&row=rev?q.prev[v]:q.next[u];
   for(int j=0;j<min(row.m,degree);j++)
    offer(rev?c.tail(row.at[j]):c.head(row.at[j]),false);
   int other=c.to[hole];
   if(must){
    int dmax=(mode&32)?6:2;
    for(int k=1;k<=dmax;k++)for(int w:{hole,other}){
     if(w>=k)offer(w-k,false);
     if(w+k<=N)offer(w+k,false);
    }
    if(mode&4)for(int k=max(0,n-5);k<n;k++){
     int w=point[k];
     if(w)offer(w-1,false);if(w<N)offer(w+1,false);
    }
   }
   if(must||mode&2){
    auto&opposite=rev?q.next[u]:q.prev[v];
    for(int j=0;j<min(opposite.m,degree);j++)
     offer(rev?c.head(opposite.at[j]):c.tail(opposite.at[j]),must);
   }
   if(must&&(mode&8192)&&(!(mode&16384)||partCount==2&&n>=4))
    for(int k=0;k<=N;k++)offer(k,false);
   if(!proposed.empty()||pick<0||(must&&quality< -cut))break;
   if(must&&!(mode&128)){
    if(quality<bestSeen-.04&&++flips>=4)break;
    bestSeen=max(bestSeen,quality);
   }
   used[pick]=1;undo[n]=hole;point[n++]=pick;
   c.toggle(hole,pick);++stats.steps;
   partCount=label();
   int open=rev?hole:pick;
   if(partCount>1){
    ++stats.multi;
    if(partCount<=repair&&gen->uni()<prob){
     patch(partCount,3,2);
     if(!proposed.empty())break;
     label();
    }
   }
   if(must&&partCount==1&&(mode&2)){
    double high=-1.e18;
    int start=(mode&1)?0:n-1;
    for(int j=start;j<=n;j++){
     int u0=j<n?point[j]:hole,t0=c.out[u0],h0=c.in[c.to[u0]];
     double f=deficit(t0,h0)+heat*gen->uni();
     if(f>high)open=u0,high=f;
    }
   }
   hole=open;
   if(mode&64)rev=gen->range(2);
  }
  for(int k=n-1;k>=1;k--){
   c.toggle(undo[k],point[k]);used[point[k]]=0;
  }
  used[root]=0;
  return !proposed.empty();
 }

 // Factor a donor path into disjoint alternating cycles. A full cycle
 // changes all its links at once. Two or more cycles can be sampled
 // together. Only after the whole exchange do we attempt a reconnection.
 template<class U> bool combine(const U&p,double fraction){
  int target[L],changed[L],a[L],b[L],m=0;bool seen[L]={};
  int prev=N;
  for(int j=0;j<=N;j++){
   int v=j<N?p[j]:N;
   target[c.tail(prev)]=c.head(v);prev=v;
  }
  auto finalize=[&](){
   if(m){
    ++stats.elite;
    int pieces=label();
    if(pieces==1)test(1);
    else if(pieces<=repair)patch(pieces,5,3);
   }
   while(m>0){--m;c.toggle(a[m],b[m]);}
  };
  for(int r=0;r<=N;r++)if(!seen[r]&&target[r]!=r){
   bool take=fraction<=0||gen->uni()<fraction;
   int x=r;
   do{
    seen[x]=true;int y=target[x];
    if(take&&y!=r){a[m]=x;b[m]=y;++m;c.toggle(x,y);}
    x=y;
   }while(x!=r);
   if(fraction<=0)finalize();
  }
  finalize();
  return !proposed.empty();
 }
 void begin(State&s,RNG&r,int rounds=15,double local=.65,double mix=.2){
  init(s,r);q.build(s,rounds,local,mix);
 }
 int clockMove=100,stamp[65536]={};
 unsigned stateId(ll a,ll b,ll d)const{
  return (a*0x9e3779b97f4a7c15ULL+b*0xd6e8feb86659fd93ULL+d*0x8790f6a1bc12b059ULL)>>48;
 }
 bool recent(const State&s)const{
  return clockMove-stamp[stateId(s.cost+c.change,s.Gi+c.gain,s.Ei+c.risk)]<24;
 }
 int uphill=0,recorded=0,accepted=0,restarts=0;
 double temperature=.074;
 int schedule=0;
 int walk(State&s,RNG&r,double stop){
  State best=s;
  double t0=elapsed(),span=max(1.e-6,stop-t0);
  int since=0,iter=0;
  stamp[stateId(s.cost,s.Gi,s.Ei)]=++clockMove;
  double w=0.,temp=temperature;
  while(true){
   if(!(iter++&63)){
    w=(elapsed()-t0)/span;if(w>=1.)break;
    temp=temperature*pow(.15,w);
    if((schedule&1))temp*=.72+.5*(1.-fmod(6*w,1.));
   }
   if((schedule&2)&&since>(N/3+10)){
    s=best;init(s,r);since=0;++restarts;
   }
   threshold=expected=temp>0?max(-.65,log(max(1e-8,r.uni()))*temp)*q.unit:1.e-12;
   int root=r.range(N+1);
   if((schedule&4)&&r.range(3)){
    for(int i=0;i<4;i++){
     int k=r.range(N+1);
     if(q.gap[c.out[k]][c.in[k]]>q.gap[c.out[root]][c.in[root]])root=k;
    }
   }
   if(!chain(root,r.range(2)))continue;
   double old=s.F();
   if(commit(s)){
    ++accepted;++since;uphill+=old<s.F();
    stamp[stateId(s.cost,s.Gi,s.Ei)]=++clockMove;
    if(s.F()>best.F()+1.e-12)best=s,since=0,++recorded;
   }
   init(s,r);
  }
  s=best;
  return recorded;
 }

};
static int checkExchange(){
 vector<int>a(N),b(N);
 for(int&v:a)v=readInt()-1;
 for(int&v:b)v=readInt()-1;
 if(!validOrder(a)||!validOrder(b))abort();
 State s;s.init(a);RNG r(137+N);
 static Exchange e;
 e.init(s,r,-100.);
 e.combine(b,1.);
 if(e.c.gain||e.c.risk||e.c.edges!=2||(a!=b&&e.proposed!=b))abort();
 e.stats={};
 auto score=[](double x){return 100*exp(x)/U;};
 double ref=s.F(),other=scoreF(b),init=elapsed();
 e.begin(s,r);
 double gen=elapsed();
 int mode=atoi(envs("EXCHANGE","0"));
 double after=s.F();
 e.temperature=(mode&1)?.078:0.;
 e.mode=103+(mode&2?8192:0)+(mode&4?16384:0);
 e.schedule=6;e.repair=0;e.kick=.29;
 e.depth=mode&32?71:33;
 e.degree=mode&8?31:mode&16?6:12;
 e.margin=.46;
 e.walk(s,r,elapsed()+atof(envs("WORK",".45")));
 auto&t=e.stats;
 printf("%.6f %.8f %.8f %.8f %.8f %lld %lld %lld %lld %lld %lld %lld %lld %d %d %d %d %d\n",
  gen-init,score(ref),score(other),score(after),score(s.F()),t.starts,t.steps,t.closed,t.multi,t.checks,t.legal,t.patched,t.elite,
  e.accepted,e.uphill,e.recorded,e.restarts,t.longest);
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
 return checkExchange();
}
