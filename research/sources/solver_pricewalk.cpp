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
 double cpu=lastCPU+(wall-lastWall);
 return max(cpu,wall*(4.75/4.82));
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
static ll fullCost(const vector<int>&p){
 ll ctx=L0,c=0;
 for(int a:p){
  c+=PIN[a]*ctx+POUT[a]*O[a];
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
static void propagateWindows(){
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
static vector<int>sidneyOrder(double deadline){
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
static void jointSeeds(vector<pair<string,vector<int>>>&seeds,RNG&rng,double deadline){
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
static vector<int>cycleCoverPath(double&coverBound){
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
static inline void deltaBlock(const State&s,Move&m){
 int a=m.a,b=m.b,c=m.c;
 int pa=s.at(a-1),x1=s.p[a],xb=s.p[b-1],y1=s.p[b],yc=s.p[c],nc=s.at(c+1);
 uint32_t o1=sr(pa,x1),o2=sr(xb,y1),o3=sr(yc,nc),n1=sr(pa,y1),n2=sr(yc,x1),n3=sr(xb,nc);
 const uint32_t M=0x1FFFFu;
 m.dGi=int((n1&M)+(n2&M)+(n3&M))-int((o1&M)+(o2&M)+(o3&M));
 m.dEi=int((n1>>17)+(n2>>17)+(n3>>17))-int((o1>>17)+(o2>>17)+(o3>>17));
 ll OA=s.PO[b]-s.PO[a],PA=s.PP[b]-s.PP[a],OB=s.PO[c+1]-s.PO[b],PB=s.PP[c+1]-s.PP[b];
 m.dC=OB*PA-OA*PB;
}
static inline bool precedenceBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 if(lenA<=lenB){
  for(int k=a;k<b;k++)for(int y:succ[s.p[k]]){
   int q=s.pos[y];
   if(q>=b&&q<=c)return false;
  }
 }
 else{
  for(int k=b;k<=c;k++)for(int x:pred[s.p[k]]){
   int q=s.pos[x];
   if(q>=a&&q<b)return false;
  }
 }
 return true;
}
static inline bool feasibleBlock(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.c,lenA=b-a,lenB=c-b+1;
 for(int k=a;k<b;k++)if(k+lenB>hi[s.p[k]])return false;
 for(int k=b;k<=c;k++)if(k-lenA<lo[s.p[k]])return false;
 return precedenceBlock(s,m);
}
static inline void applyBlock(State&s,const Move&m){
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }
 s.rebuild(m.a,m.c);
}
static inline void deltaSwap(const State&s,Move&m){
 int p1=m.a,p2=m.c;
 int x=s.p[p1],y=s.p[p2],a=s.at(p1-1),b=s.p[p1+1],c=s.p[p2-1],d=s.at(p2+1);
 uint32_t o1=sr(a,x),o2=sr(x,b),o3=sr(c,y),o4=sr(y,d),n1=sr(a,y),n2=sr(y,b),n3=sr(c,x),n4=sr(x,d);
 const uint32_t M=0x1FFFFu;
 m.dGi=int((n1&M)+(n2&M)+(n3&M)+(n4&M))-int((o1&M)+(o2&M)+(o3&M)+(o4&M));
 m.dEi=int((n1>>17)+(n2>>17)+(n3>>17)+(n4>>17))-int((o1>>17)+(o2>>17)+(o3>>17)+(o4>>17));
 ll OM=s.PO[p2]-s.PO[p1+1],PM=s.PP[p2]-s.PP[p1+1];
 m.dC=(O[y]-O[x])*PM+O[y]*PIN[x]+OM*PIN[x]-O[x]*PIN[y]-OM*PIN[y];
}
static inline bool precedenceSwap(const State&s,const Move&m){
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 for(int z:succ[x]){
  int q=s.pos[z];
  if(q>p1&&q<=p2)return false;
 }
 for(int z:pred[y]){
  int q=s.pos[z];
  if(q>=p1&&q<p2)return false;
 }
 return true;
}
static inline bool feasibleSwap(const State&s,const Move&m){
 int p1=m.a,p2=m.c,x=s.p[p1],y=s.p[p2];
 if(hi[x]<p2||lo[y]>p1)return false;
 return precedenceSwap(s,m);
}
static inline void applySwap(State&s,const Move&m){
 swap(s.p[m.a],s.p[m.c]);
 s.rebuild(m.a,m.c);
}
static inline int pickDist(RNG&rng){
 if(N<=1)return 1;
 uint64_t r=rng.next();
 uint32_t hi32=(uint32_t)(r>>32),lo32=(uint32_t)r;
 int lim=(lo32<3435973837u)?min(N-1,12):(N-1);
 return 1+(int)(((uint64_t)hi32*(uint32_t)lim)>>32);
}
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
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.55*x+.45*(bPrice*second+(1-bPrice)*best);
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
static inline bool fourPrec(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 for(int k=a;k<b;k++)for(int v:succ[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<d)return false;
 for(int k=c;k<d;k++)for(int v:pred[s.p[k]])if(s.pos[v]>=b&&s.pos[v]<c)return false;
 return true;
}
static inline bool fourFeas(const State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 for(int k=a;k<b;k++)if(k+d-b>hi[s.p[k]])return false;
 for(int k=c;k<d;k++)if(k+a-c<lo[s.p[k]])return false;
 int step=d-c-(b-a);
 if(step)for(int k=b;k<c;k++)if(k+step<lo[s.p[k]]||k+step>hi[s.p[k]])return false;
 return fourPrec(s,m);
}
static void fourApply(State&s,const Move&m){
 int a=m.a,b=m.b,c=m.j,d=m.c+1;
 int temp[505];auto p=s.p.data();
 copy(p+a,p+b,temp);
 copy(p+c,p+d,temp+(b-a));
 memmove(p+a+(d-c),p+b,(c-b)*sizeof(int));
 copy(temp,temp+(b-a),p+d-(b-a));
 copy(temp+(b-a),temp+(b-a)+(d-c),p+a);
 s.rebuild(a,d-1);
}

static inline bool feasibleMove(const State&s,const Move&m){
 return m.type==2?fourFeas(s,m):m.type==0?feasibleBlock(s,m):feasibleSwap(s,m);
}
static inline void applyMove(State&s,const Move&m){
 if(m.type==2)fourApply(s,m);else if(m.type==0)applyBlock(s,m);
 else applySwap(s,m);
 s.cost+=m.dC;
 s.Gi+=m.dGi;
 s.Ei+=m.dEi;
 s.syncGE();
}
static inline double deltaF(const State&s,const Move&m,int phase,double price=1.0){
 if(phase==0)return-(double)m.dC*INV_B;
 const double v=dlogqFast(s.G,s.invQG,(double)m.dGi*0.001)-price*(double)m.dC*INV_B-(double)m.dEi*2e-6;
 return(s.cost+m.dC>B&&m.dC>0)?-numeric_limits<double>::infinity():v;
}
static State BEST;
static double BEST_F=-numeric_limits<double>::infinity();
static void offerBest(const State&s){
 if(s.cost>B)return;
 double f=s.F();
 if(f>BEST_F){
  BEST_F=f;
  BEST=s;
 }
}
static void polish(State&s,double deadline){
 vector<int>firstSucc(N),lastPred(N);
 bool improved=true;
 while(improved&&elapsed()<deadline){
  improved=false;
  for(int a=0;a<N&&elapsed()<deadline;a++)for(int len=1;len<=4;len++)for(int dir=0;dir<2;dir++)for(int d=1;d<N;d++){
   Move m;
   m.type=0;
   if(dir==0){
    m.a=a;
    m.b=a+len;
    m.c=m.b+d-1;
   }
   else{
    m.b=a;
    m.c=a+len-1;
    m.a=a-d;
   }
   if(m.a<0||m.c>=N||m.b>m.c)break;
   deltaBlock(s,m);
   if(deltaF(s,m,1)>1e-12&&feasibleMove(s,m)){
    applyMove(s,m);
    improved=true;
   }
  }
  if(elapsed()>=deadline)break;
  for(int i=0;i<N;++i){
   int fs=N,lp=-1;
   for(int v:succ[s.p[i]])fs=min(fs,s.pos[v]);
   for(int u:pred[s.p[i]])lp=max(lp,s.pos[u]);
   firstSucc[i]=fs;
   lastPred[i]=lp;
  }
  for(int a=0;a+2<N&&elapsed()<deadline;++a){
   int x=s.p[a],cMax=min({
    N-1,hi[x],firstSucc[a]-1
   }
   );
   for(int c=a+2;c<=cMax;++c){
    int y=s.p[c];
    if(lo[y]>a||lastPred[c]>=a)continue;
    Move m{
    }
    ;
    m.type=1;
    m.a=a;
    m.b=-1;
    m.c=c;
    deltaSwap(s,m);
    if(deltaF(s,m,1)>1e-12&&feasibleSwap(s,m)){
     applyMove(s,m);
     improved=true;
     break;
    }
   }
  }
 }
 offerBest(s);
}
static void considerRoute(State&incumbent,const vector<int>&order){
 State candidate;
 candidate.init(order);
 bool improves=incumbent.cost>B?candidate.cost<incumbent.cost:candidate.cost<=B&&candidate.F()>incumbent.F()+1e-12;
 if(improves&&validOrder(order)){
  incumbent=std::move(candidate);
  offerBest(incumbent);
 }
}
struct PriceWalk{
 int hits[506][506],prev[505][24],count[505],out[505][24],num[505];
 int penalty(int a,int b)const{return hits[a+1][b+1];}
 void solve(State&s,RNG&r,double end){
  if(s.cost>B||N<4)return;
  edgePrices(1./max(1.,Qsum+s.G));makeCandidates();
  for(int i=0;i<N;i++){
   int q[505],nc=0;
   for(int j=0;j<N;j++)if(weight[j][i]>-100)q[nc++]=j;
   int k=min(24,nc);
   partial_sort(q,q+k,q+nc,[&](int x,int y){return weight[x][i]-res[x]>weight[y][i]-res[y];});
   count[i]=k;copy(q,q+k,prev[i]);
   num[i]=int(preferred[i].size());copy(preferred[i].begin(),preferred[i].end(),out[i]);
  }
  const double unit=.002+100./max(1.,Qsum+s.G);
  double toll=unit*atof(envs("GUIDE",".075"));
  unsigned fourRate=atoi(envs("FOUR","115"));
  int length=atoi(envs("LENGTH","7"));
  int patience=atoi(envs("DELAY","1800"));
  int batch=atoi(envs("BATCH","12"));
  int pressureCount=0,accept=0;
  int weak[505],weakN=0;
  int stale=0,wait=0;
  long it=0;
  auto pick=[&](int n){return r.range(r.range(n)+1);};
  auto expose=[&](){
   pair<double,int>score[505];
   for(int i=0;i+1<N;i++){
    int a=s.p[i],b=s.p[i+1];
    double loss=.15*unit+res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b)+.05*tax[a][b];
    score[i]={-loss*(.86+.28*r.uni())/(1.+penalty(a,b)),a};
   }
   weakN=min(batch,N-1);
   nth_element(score,score+weakN-1,score+N-1);
   for(int j=0;j<weakN;j++){
    int a=score[j].second,b=s.p[s.pos[a]+1];
    weak[j]=a;hits[a+1][b+1]++;
   }
  };
  int window[505]={};
  bool hard=getenv("STRICT");
  int violation=0;
  double wmul=unit*.018;
  while(true){
   if(!(++it&4095)&&elapsed()>=end)break;
   if(++stale>=patience){
    stale=0;pressureCount++;expose();
    if(pressureCount%90==0){
     for(int i=0;i<=N;i++)for(int j=0;j<=N;j++)hits[i][j]=hits[i][j]*3/4;
    }
    if(++wait>160){
     s=BEST;violation=0;fill_n(window,N,0);wait=0;weakN=0;wmul=unit*.018;
    }
    if(violation)wmul=min(wmul*1.25,unit);
    else wmul=max(unit*.018,wmul*.92);
   }
   unsigned bits=r.next();
   int u=(weakN&&(bits&3)==0)?weak[r.range(weakN)]:r.range(N);
   if(!num[u])continue;
   int i=s.pos[u]+1,j;
   if((bits&28)==0)j=r.range(N);
   else j=s.pos[out[u][pick(num[u])]];
   if(i==j||i==j+1)continue;
   if(((bits>>11)&255)<fourRate){
    int a=min(i,j),c=max(i,j),k=c-a;
    if(k<2)continue;
    int l=1+r.range(1+r.range(length)),m=(bits&256)?l:1+r.range(1+r.range(length));
    int b=a+l,d=c+m;
    if(bits&64)b=a,d=c,a-=l,c-=m;
    if(a<0||b>=c||d>N)continue;
    int st=s.p[a],en=s.p[c];
    if(a+d-b>hi[st]+6||a<lo[en]-6)continue;
    Move move;move.type=2;move.a=a;move.b=b;move.j=c;move.c=d-1;
    auto cross=[&](int h,int k){
     int x=s.at(h-1),y=s.at(k-1),v=s.at(h),w=s.at(k);
     uint32_t old1=sr(x,v),old2=sr(y,w),r1=sr(x,w),r2=sr(y,v);
     move.dGi+=int((r1&131071)+(r2&131071))-int((old1&131071)+(old2&131071));
     move.dEi+=int((r1>>17)+(r2>>17))-int((old1>>17)+(old2>>17));
     return penalty(x,v)+penalty(y,w)-penalty(x,w)-penalty(y,v);
    };
    int h=cross(a,c)+cross(b,d);
    move.dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
    if(s.cost+move.dC>B)continue;
    double plus=deltaF(s,move,1)+toll*h;
    if(plus+wmul*violation<=1.e-11)continue;
    int diff=0;
    auto valid=[&](int start,int finish,int dx){
     for(int q=start;q<finish;q++){
      int v=s.p[q],at=q+dx;
      int miss=max(0,max(lo[v]-at,at-hi[v]));
      if(miss>(hard?0:6))return false;
      diff+=miss-window[v];
     }
     return true;
    };
    if(!valid(a,b,d-b)||!valid(c,d,a-c)||(m!=l&&!valid(b,c,m-l))||plus-wmul*diff<=1.e-11||!fourPrec(s,move))continue;
    applyMove(s,move);
    violation+=diff;
    if(diff||violation)for(int q=a;q<d;q++){int v=s.p[q];window[v]=max(0,max(lo[v]-q,q-hi[v]));}
    stale=0;accept++;
    if(!violation&&s.F()>BEST_F+1e-12){offerBest(s);wait=0;}
    continue;
   }
   int t;
   if((bits&32)&&i<N&&count[s.p[i]]&&(bits&128)){
    int v=s.p[i];t=s.pos[prev[v][pick(count[v])]]+1;
   }else if((bits&32)&&j>0&&num[s.p[j-1]]){
    int v=s.p[j-1];t=s.pos[out[v][pick(num[v])]];
   }else{
    int len=(bits&256)?1:(bits&512)?2+r.range(5):1+r.range(min(N,30));
    if(i<j)t=(bits&64)?j+len:i-len;
    else t=(bits&64)?i-len:j+len;
   }
   if(t<0||t>N)continue;
   Move m;
   if(i<j){
    if(t>j){m.a=i;m.b=j;m.c=t-1;}
    else if(t<i){m.a=t;m.b=i;m.c=j-1;}
    else continue;
   }else{
    if(t<=j||t>=i)continue;
    m.a=j;m.b=t;m.c=i-1;
   }
   int a=m.a,b=m.b,c=m.c;
   int x=s.p[a],y=s.p[b];
   if(a+c-b+1>hi[x]+6||a<lo[y]-6)continue;
   deltaBlock(s,m);
   if(s.cost+m.dC>B)continue;
   int p=s.at(a-1),q=s.p[b-1],v=s.p[c],z=s.at(c+1);
   int change=penalty(p,x)+penalty(q,y)+penalty(v,z)-penalty(p,y)-penalty(q,z)-penalty(v,x);
   double gain=deltaF(s,m,1)+toll*change;
   if(gain+wmul*violation<=1e-11)continue;
   int dw=0;bool ok=true;
   for(int k=a;k<=c;k++){
    int w=s.p[k],to=k+(k<b?c-b+1:a-b);
    int miss=max(0,max(lo[w]-to,to-hi[w]));
    if(miss>(hard?0:6)){ok=false;break;}
    dw+=miss-window[w];
   }
   if(!ok||gain-wmul*dw<=1e-11||!precedenceBlock(s,m))continue;
   applyBlock(s,m);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
   violation+=dw;
   if(dw||violation)for(int k=a;k<=c;k++){int w=s.p[k];window[w]=max(0,max(lo[w]-k,k-hi[w]));}
   else for(int k=a;k<=c;k++)window[s.p[k]]=0;
   stale=0;accept++;
   if(!violation&&s.F()>BEST_F+1e-12){offerBest(s);wait=0;}
  }
  fprintf(stderr,"passes %d changes %d moves %ld\n",pressureCount,accept,it);
 }
};
static void frontierSearch(State&s,RNG&rng,int width,int maxRun,double costWeight,double deadline){
 struct Unit{
  int begin,end,earliest,latest;
  ll tokens,price;
 }
 ;
 vector<Unit>units;
 vector<int>owner(N);
 for(int a=0;a<N;){
  int b=min(N,a+1+rng.range(maxRun));
  Unit u{
   a,b,0,N,s.PO[b]-s.PO[a],s.PP[b]-s.PP[a]
  }
  ;
  for(int h=a;h<b;++h){
   int v=s.p[h];
   owner[v]=units.size();
   u.earliest=max(u.earliest,lo[v]-(h-a));
   u.latest=min(u.latest,hi[v]-(h-a));
  }
  units.push_back(u);
  a=b;
 }
 const int n=units.size();
 width=min(width,n);
 const int masks=1<<(width-1),span=2*width,cells=masks*span;
 const double impossible=-1e100;
 vector<int>needed(n*width,0);
 for(int front=0;front<n;++front)for(int t=0;t<width&&front+t<n;++t){
  const Unit&u=units[front+t];
  for(int h=u.begin;h<u.end;++h)for(int p:pred[s.p[h]]){
   int idx=owner[p];
   if(idx>=front&&idx!=front+t)needed[front*width+t]|=1<<(idx-front);
  }
 }
 const double slope=1.0/max(1.0,Qsum+s.G);
 vector<double>link(n*(4*width+1));
 for(int a=0;a<n;++a)for(int b=max(0,a-2*width);b<min(n,a+2*width+1);++b){
  int x=s.p[units[a].end-1],y=s.p[units[b].begin];
  link[a*(4*width+1)+2*width+b-a]=slope*sv(x,y)-0.002*rv(x,y);
 }
 vector<double>dp(cells,impossible),next(cells);
 vector<unsigned short>back((n+1)*cells);
 vector<int>count(masks),advance(1<<width);
 for(int m=1;m<masks;++m)count[m]=count[m>>1]+(m&1);
 for(int m=1;m<(1<<width);++m)advance[m]=(m&1)?1+advance[m>>1]:0;
 dp[width-1]=0;
 for(int layer=0;layer<n;++layer){
  if((layer&7)==0&&elapsed()>=deadline)return;
  fill(next.begin(),next.end(),impossible);
  for(int m=0;m<masks;++m){
   int front=layer-count[m];
   if(front<0||front>=n)continue;
   int selected=m<<1;
   if(n-front<width&&(selected>>(n-front)))continue;
   int pos=units[front].begin;
   ll ctx=L0+s.PO[pos];
   for(int bits=selected;bits;bits&=bits-1){
    const auto&u=units[front+__builtin_ctz(bits)];
    pos+=u.end-u.begin;
    ctx+=u.tokens;
   }
   int available=((1<<min(width,n-front))-1)&~selected;
   for(;available;available&=available-1){
    int t=__builtin_ctz(available),b=front+t;
    if((needed[front*width+t]&~selected)||pos<units[b].earliest||pos>units[b].latest)continue;
    int combined=selected|(1<<t),shift=advance[combined],dest=(combined>>(shift+1))*span+width+t-shift;
    double best=impossible;
    int prior=0;
    for(int z=0;z<span;++z){
     double val=dp[m*span+z];
     if(val==impossible)continue;
     int a=front+z-width;
     if(a>=0)val+=link[a*(4*width+1)+2*width+b-a];
     if(val>best){
      best=val;
      prior=m*span+z;
     }
    }
    if(best==impossible)continue;
    best-=costWeight*double(ctx*units[b].price)/B;
    if(best>next[dest]){
     next[dest]=best;
     back[(layer+1)*cells+dest]=prior;
    }
   }
  }
  dp.swap(next);
 }
 int z=max_element(dp.begin(),dp.begin()+span)-dp.begin();
 if(dp[z]==impossible)return;
 vector<int>p(N);
 int end=N;
 for(int layer=n;layer>0;--layer){
  int front=layer-count[z/span],idx=front+z%span-width;
  const auto&u=units[idx];
  end-=u.end-u.begin;
  copy(s.p.begin()+u.begin,s.p.begin()+u.end,p.begin()+end);
  z=back[layer*cells+z];
 }
 considerRoute(s,p);
}
static void exactBudget(State&s){
 if(N>18||s.cost<=B)return;
 const int size=1<<N;
 vector<ll>ctx(size,L0),best(size,B+1);
 vector<unsigned char>parent(size);
 vector<int>need(N,0);
 for(int v=0;v<N;++v)for(int p:pred[v])need[v]|=1<<p;
 best[0]=0;
 for(int mask=0;mask<size;++mask){
  if(mask)ctx[mask]=ctx[mask&(mask-1)]+O[__builtin_ctz(mask)];
  if(best[mask]>B)continue;
  int pos=__builtin_popcount(mask);
  for(int left=(size-1)^mask;left;left&=left-1){
   int v=__builtin_ctz(left);
   if((need[v]&~mask)||pos<lo[v]||pos>hi[v])continue;
   ll cost=best[mask]+ctx[mask]*PIN[v]+O[v]*POUT[v];
   int dest=mask|(1<<v);
   if(cost<best[dest]){
    best[dest]=cost;
    parent[dest]=v;
   }
  }
 }
 if(best.back()<=B){
  vector<int>p(N);
  int mask=size-1;
  for(int k=N-1;k>=0;--k){
   p[k]=parent[mask];
   mask^=1<<p[k];
  }
  s.init(p);
  offerBest(s);
 }
}
static void exactBitmaskDP(State&s,double deadline){
 if(N<2||N>15||elapsed()>=deadline)return;
 const int size=1<<N;
 vector<ll>ctx(size,L0);
 for(int m=1;m<size;++m)ctx[m]=ctx[m&(m-1)]+O[__builtin_ctz(m)];
 vector<int>need(N,0);
 for(int v=0;v<N;++v)for(int u:pred[v])need[v]|=1<<u;
 auto solveLinear=[&](double slope,double price)->vector<int>{
  const double NEG=-1e100;
  vector<double>dp((size_t)size*N,NEG);
  vector<uint8_t>par((size_t)size*N,255);
  double cw=price*INV_B;
  for(int v=0;v<N;++v)if(!need[v]&&lo[v]==0)dp[(size_t)(1<<v)*N+v]=-cw*(double)(L0*PIN[v]+O[v]*POUT[v]);
  for(int m=1;m<size;++m){
   if((m&1023)==0&&elapsed()>=deadline)return{
   }
   ;
   int pos=__builtin_popcount(m);
   if(pos>=N)continue;
   ll c=ctx[m];
   const double*row=&dp[(size_t)m*N];
   for(int bits=((size-1)^m);bits;bits&=bits-1){
    int v=__builtin_ctz(bits);
    if((need[v]&~m)||pos<lo[v]||pos>hi[v])continue;
    double costTerm=cw*(double)(c*PIN[v]+O[v]*POUT[v]),bestV=NEG;
    int bestU=-1;
    for(int ub=m;ub;ub&=ub-1){
     int u=__builtin_ctz(ub);
     double val=row[u];
     if(val<=-1e90)continue;
     double nv=val+slope*sv(u,v)-0.002*rv(u,v)-costTerm;
     if(nv>bestV){
      bestV=nv;
      bestU=u;
     }
    }
    if(bestU>=0){
     size_t idx=(size_t)(m|(1<<v))*N+v;
     if(bestV>dp[idx]){
      dp[idx]=bestV;
      par[idx]=(uint8_t)bestU;
     }
    }
   }
  }
  int bestLast=-1;
  double bestVal=NEG;
  for(int v=0;v<N;++v){
   double val=dp[(size_t)(size-1)*N+v];
   if(val>bestVal){
    bestVal=val;
    bestLast=v;
   }
  }
  if(bestLast<0)return{
  }
  ;
  vector<int>p(N);
  int m=size-1,cur=bestLast;
  for(int k=N-1;k>=0;--k){
   p[k]=cur;
   int prev=par[(size_t)m*N+cur];
   m^=(1<<cur);
   cur=prev;
  }
  return p;
 }
 ;
 double price=1.0;
 for(int iter=0;iter<5&&elapsed()<deadline;++iter){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
 }
}
static bool smallSearch(State&s,double deadline){
 vector<int>order(N),need(N);
 for(int v=0;v<N;++v)for(int u:pred[v])need[v]|=1<<u;
 unsigned visits=0;
 bool stopped=false;
 auto dfs=[&](auto&&self,int k,int mask,ll ctx,ll cost,double g,double e)->void{
  if((++visits&4095)==0&&elapsed()>=deadline)stopped=true;
  if(stopped||cost>B)return;
  if(k==N){
   double f=logq(g)-double(cost)/B-0.002*e;
   if(f>BEST_F){
    s.init(order);
    offerBest(s);
   }
   return;
  }
  for(int v=0;v<N;++v)if(!(mask&(1<<v))&&hi[v]<k)return;
  for(int v=0;v<N;++v){
   if((mask&(1<<v))||(need[v]&~mask)||lo[v]>k)continue;
   int last=k?order[k-1]:-1;
   order[k]=v;
   self(self,k+1,mask|(1<<v),ctx+O[v],cost+PIN[v]*ctx+POUT[v]*O[v],g+sv(last,v),e+rv(last,v));
  }
 }
 ;
 dfs(dfs,0,0,L0,0,0,0);
 return!stopped;
}
// Guided path search. One instance per process.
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
  Qsum+=Qv[i];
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
 double maxRowS=0;
 for(int a=0;a<N;a++){
  double m=0;
  for(int b=0;b<N;b++)m=max(m,sv(a,b));
  maxRowS+=m;
 }
 QG_EST=max(1.0,Qsum+0.7*maxRowS);
 toll=.15;slotPrices();edgePrices(1.0/QG_EST);
 makeCandidates();
 vector<pair<string,vector<int>>>seeds;
 vector<int>edf=scheduleBy([](int,int v){
  return smithRatio(v);
 }
 );
 if(edf.empty()||!validOrder(edf)){
  vector<char>none(N,0);
  edf.clear();
  edfFrom(none,0,&edf);
 }
 seeds.push_back({
  "edf",edf
 }
 );
 if(N>1)seeds.push_back({
  "sidney",repairToward(sidneyOrder(min(TL*0.14,elapsed()+0.55)))
 }
 );
 if(N>1)seeds.push_back({
  "nn",scheduleBy([](int last,int v){
   return last<0?1e-9*smithRatio(v):wEdge(last,v);
  }
  )
 }
 );
 double coverBound=0;
 if(N>1&&N<=600)seeds.push_back({
  "cc",repairToward(cycleCoverPath(coverBound))
 }
 );
 if(N>10)jointSeeds(seeds,rng,TL*0.13);
 State cur;
 bool have=false;
 double bestSeedF=-numeric_limits<double>::infinity();
 ll bestSeedCost=numeric_limits<ll>::max();
 for(auto&[name,p]:seeds){
  if(!validOrder(p))continue;
  ll c=fullCost(p);
  double f=scoreF(p);
  bool better=!have||(c<=B&&(bestSeedCost>B||f>bestSeedF))||(c>B&&bestSeedCost>B&&c<bestSeedCost);
  if(better){
   cur.init(p);
   have=true;
   bestSeedF=f;
   bestSeedCost=c;
  }
 }
 if(!have){
  if(!validOrder(edf))return 1;
  cur.init(edf);
 }
 offerBest(cur);
 bool exact=N<=10&&smallSearch(cur,TL*0.8);
 if(N>=2&&!exact){

  exactBudget(cur);
  if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));
  if(cur.cost>B){
   frontierSearch(cur,rng,7,1,1e10,TL*0.2);
  }
  offerBest(cur);
  static PriceWalk rb;
  rb.solve(cur,rng,TL*.945);
  State s=BEST.p.empty()?cur:BEST;
  polish(s,TL*0.994);
  if(!BEST.p.empty()&&elapsed()<TL){
   s=BEST;
   polish(s,TL);
  }
 }
 const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;
 string buf;
 for(int k=0;k<N;k++){
  buf+=to_string(out[k]+1);
  buf+=k+1<N?' ':'\n';
 }
 fputs(buf.c_str(),stdout);
 return 0;
}
