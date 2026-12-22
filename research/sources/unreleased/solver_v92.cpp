// v92: from-scratch solver. Annealing over segment moves and swaps with exact
// log-score deltas. Only the timer block is shared with v38 (harness contract).
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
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
static const char*envs(const char*k,const char*d){const char*v=getenv(k);return v?v:d;}

struct RNG{
 uint64_t s;
 explicit RNG(uint64_t x):s(x?x:88172645463325252ULL){}
 uint64_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
 double uni(){return(next()>>11)*(1.0/9007199254740992.0);}
 int range(int n){return(int)(((next()>>32)*(uint64_t)(uint32_t)n)>>32);}
};

// ---------------- input ----------------
static char*ibuf;static size_t ipos;
static void skipWs(){while(ibuf[ipos]&&(ibuf[ipos]==' '||ibuf[ipos]=='\n'||ibuf[ipos]=='\r'||ibuf[ipos]=='\t'))ipos++;}
static ll readInt(){skipWs();bool neg=false;if(ibuf[ipos]=='-'){neg=true;ipos++;}ll v=0;while(ibuf[ipos]>='0'&&ibuf[ipos]<='9')v=v*10+(ibuf[ipos++]-'0');return neg?-v:v;}
// decimal with up to 3 fraction digits -> thousandths
static ll readMilli(){skipWs();bool neg=false;if(ibuf[ipos]=='-'){neg=true;ipos++;}ll v=0;while(ibuf[ipos]>='0'&&ibuf[ipos]<='9')v=v*10+(ibuf[ipos++]-'0');int d=0;if(ibuf[ipos]=='.'){ipos++;while(ibuf[ipos]>='0'&&ibuf[ipos]<='9'){if(d<3){v=v*10+(ibuf[ipos]-'0');d++;}ipos++;}}while(d<3){v*=10;d++;}return neg?-v:v;}

static int N,M;static ll L0,B;
static vector<ll> LEN,PIN,POUT;static vector<double> Qv;static double Qsum;
static vector<float> GM,RM;   // (N+1)x(N+1), index N = virtual end
static vector<int> LO,HI;     // 1-based positions
static vector<vector<int>> SUC,PRE;

static inline float gg(int a,int b){return GM[(size_t)a*(N+1)+b];}
static inline float rr(int a,int b){return RM[(size_t)a*(N+1)+b];}

// ---------------- state ----------------
struct State{
 vector<int> arr,pos;      // arr[0]=arr[N+1]=N (virtual); arr[1..N]
 vector<ll> PL,PP;         // prefix sums of len/pin over arr[1..k]
 ll C;double G,E;
 void build(){
  pos.assign(N+1,0);PL.assign(N+2,0);PP.assign(N+2,0);
  for(int k=1;k<=N;k++){pos[arr[k]]=k;PL[k]=PL[k-1]+LEN[arr[k]];PP[k]=PP[k-1]+PIN[arr[k]];}
  C=0;for(int k=1;k<=N;k++)C+=PIN[arr[k]]*(L0+PL[k-1])+POUT[arr[k]]*LEN[arr[k]];
  G=0;E=0;for(int k=1;k<N;k++){G+=gg(arr[k],arr[k+1]);E+=rr(arr[k],arr[k+1]);}
 }
 void refresh(int a,int b){for(int k=a;k<=b;k++){pos[arr[k]]=k;PL[k]=PL[k-1]+LEN[arr[k]];PP[k]=PP[k-1]+PIN[arr[k]];}}
 double score()const{return log(Qsum+G)-(double)C/(double)B-0.002*E;}
};
// edge value at the ends: the virtual node contributes nothing
static void zeroVirtual(){for(int i=0;i<=N;i++){GM[(size_t)i*(N+1)+N]=0;GM[(size_t)N*(N+1)+i]=0;RM[(size_t)i*(N+1)+N]=0;RM[(size_t)N*(N+1)+i]=0;}}

// ---------------- construction ----------------
static bool edf(State&s,const vector<double>&key){
 // earliest deadline first; ties broken by key (smaller first)
 vector<int> indeg(N,0);for(int u=0;u<N;u++)for(int v:SUC[u])indeg[v]++;
 vector<char> used(N,0);s.arr.assign(N+2,N);
 for(int k=1;k<=N;k++){
  int best=-1;
  for(int a=0;a<N;a++)if(!used[a]&&indeg[a]==0&&LO[a]<=k){
   if(best<0||HI[a]<HI[best]||(HI[a]==HI[best]&&key[a]<key[best]))best=a;
  }
  if(best<0)return false;
  used[best]=1;s.arr[k]=best;for(int v:SUC[best])indeg[v]--;
 }
 s.build();
 for(int k=1;k<=N;k++)if(k<LO[s.arr[k]]||k>HI[s.arr[k]])return false;
 return true;
}

// ---------------- search ----------------
static int K=10;static vector<int> CO,CI; // out/in candidate lists, N*K
static RNG rng(12345);
static double TL;

struct Mv{int type,i,j,k,l;};
// type 3: exchange segments [i..j] and [k..l], j+1<k
// type 0: segment [i..j] moved forward to after k (k>j)
// type 1: segment [i..j] moved backward to before k (k<i)
// type 2: swap positions i<j

static inline bool precOkFwd(const State&s,int i,int j,int k){
 for(int t=i;t<=j;t++)for(int v:SUC[s.arr[t]]){int p=s.pos[v];if(p>j&&p<=k)return false;}
 return true;
}
static inline bool precOkBwd(const State&s,int i,int j,int k){
 for(int t=i;t<=j;t++)for(int v:PRE[s.arr[t]]){int p=s.pos[v];if(p>=k&&p<i)return false;}
 return true;
}

// deltas
struct D{double dG,dE;ll dC;};
static inline D evalMove(const State&s,const Mv&m){
 const int*a=s.arr.data();D d;
 if(m.type==0){
  int i=m.i,j=m.j,k=m.k;
  int p=a[i-1],f=a[i],l=a[j],x=a[j+1],y=a[k],z=a[k+1];
  d.dG=(double)gg(p,x)+gg(y,f)+gg(l,z)-gg(p,f)-gg(l,x)-gg(y,z);
  d.dE=(double)rr(p,x)+rr(y,f)+rr(l,z)-rr(p,f)-rr(l,x)-rr(y,z);
  ll LS=s.PL[j]-s.PL[i-1],PS=s.PP[j]-s.PP[i-1],LX=s.PL[k]-s.PL[j],PX=s.PP[k]-s.PP[j];
  d.dC=PS*LX-PX*LS;
 }else if(m.type==1){
  int i=m.i,j=m.j,k=m.k;
  int w=a[k-1],y=a[k],p=a[i-1],f=a[i],l=a[j],x=a[j+1];
  d.dG=(double)gg(w,f)+gg(l,y)+gg(p,x)-gg(w,y)-gg(p,f)-gg(l,x);
  d.dE=(double)rr(w,f)+rr(l,y)+rr(p,x)-rr(w,y)-rr(p,f)-rr(l,x);
  ll LS=s.PL[j]-s.PL[i-1],PS=s.PP[j]-s.PP[i-1],LX=s.PL[i-1]-s.PL[k-1],PX=s.PP[i-1]-s.PP[k-1];
  d.dC=PX*LS-PS*LX;
 }else if(m.type==3){
  int i=m.i,j=m.j,k=m.k,l=m.l;
  int p=a[i-1],f1=a[i],l1=a[j],mf=a[j+1],ml=a[k-1],f2=a[k],l2=a[l],x=a[l+1];
  d.dG=(double)gg(p,f2)+gg(l2,mf)+gg(ml,f1)+gg(l1,x)-gg(p,f1)-gg(l1,mf)-gg(ml,f2)-gg(l2,x);
  d.dE=(double)rr(p,f2)+rr(l2,mf)+rr(ml,f1)+rr(l1,x)-rr(p,f1)-rr(l1,mf)-rr(ml,f2)-rr(l2,x);
  ll L1=s.PL[j]-s.PL[i-1],P1=s.PP[j]-s.PP[i-1],LM=s.PL[k-1]-s.PL[j],PM=s.PP[k-1]-s.PP[j],L2=s.PL[l]-s.PL[k-1],P2=s.PP[l]-s.PP[k-1];
  d.dC=(P1*LM-PM*L1)+(P1*L2-P2*L1)+(PM*L2-P2*LM);
 }else{
  int i=m.i,j=m.j;int A=a[i],Bb=a[j];
  if(j==i+1){
   int p=a[i-1],x=a[j+1];
   d.dG=(double)gg(p,Bb)+gg(Bb,A)+gg(A,x)-gg(p,A)-gg(A,Bb)-gg(Bb,x);
   d.dE=(double)rr(p,Bb)+rr(Bb,A)+rr(A,x)-rr(p,A)-rr(A,Bb)-rr(Bb,x);
  }else{
   int p=a[i-1],q=a[i+1],u=a[j-1],x=a[j+1];
   d.dG=(double)gg(p,Bb)+gg(Bb,q)+gg(u,A)+gg(A,x)-gg(p,A)-gg(A,q)-gg(u,Bb)-gg(Bb,x);
   d.dE=(double)rr(p,Bb)+rr(Bb,q)+rr(u,A)+rr(A,x)-rr(p,A)-rr(A,q)-rr(u,Bb)-rr(Bb,x);
  }
  ll LM=s.PL[j-1]-s.PL[i],PM=s.PP[j-1]-s.PP[i];
  d.dC=PIN[A]*(LEN[Bb]+LM)-PIN[Bb]*(LEN[A]+LM)+PM*(LEN[Bb]-LEN[A]);
 }
 return d;
}
static long FS[4];
struct State;static inline bool precOnly(const State&s,const Mv&m);
static inline int vio(int a,int p){return (p<LO[a]?LO[a]-p:0)+(p>HI[a]?p-HI[a]:0);}
// window violation change: S part (moved segment / swapped pair)
static inline int dvS(const State&s,const Mv&m){
 const int*a=s.arr.data();int r=0;
 if(m.type==0){int sh=m.k-m.j;for(int t=m.i;t<=m.j;t++)r+=vio(a[t],t+sh)-vio(a[t],t);}
 else if(m.type==1){int sh=m.i-m.k;for(int t=m.i;t<=m.j;t++)r+=vio(a[t],t-sh)-vio(a[t],t);}
 else if(m.type==3){int n1=m.j-m.i+1,n2=m.l-m.k+1,nm=m.k-m.j-1;
  for(int t=m.i;t<=m.j;t++)r+=vio(a[t],t+n2+nm)-vio(a[t],t);
  for(int t=m.k;t<=m.l;t++)r+=vio(a[t],t-n1-nm)-vio(a[t],t);}
 else{int A=a[m.i],Bb=a[m.j];r=vio(A,m.j)-vio(A,m.i)+vio(Bb,m.i)-vio(Bb,m.j);}
 return r;
}
static inline int dvX(const State&s,const Mv&m){
 const int*a=s.arr.data();int r=0;
 if(m.type==0){int ls=m.j-m.i+1;for(int t=m.j+1;t<=m.k;t++)r+=vio(a[t],t-ls)-vio(a[t],t);}
 else if(m.type==1){int ls=m.j-m.i+1;for(int t=m.k;t<m.i;t++)r+=vio(a[t],t+ls)-vio(a[t],t);}
 else if(m.type==3){int sh=(m.l-m.k)-(m.j-m.i);if(sh)for(int t=m.j+1;t<m.k;t++)r+=vio(a[t],t+sh)-vio(a[t],t);}
 return r;
}
static inline bool precOnly(const State&s,const Mv&m){
 const int*a=s.arr.data();
 if(m.type==0)return precOkFwd(s,m.i,m.j,m.k);
 if(m.type==1)return precOkBwd(s,m.i,m.j,m.k);
 if(m.type==3){
  for(int t=m.i;t<=m.j;t++)for(int v:SUC[a[t]]){int p=s.pos[v];if(p>m.j&&p<=m.l)return false;}
  for(int t=m.k;t<=m.l;t++)for(int v:PRE[a[t]]){int p=s.pos[v];if(p>=m.i&&p<m.k)return false;}
  return true;
 }
 int A=a[m.i],Bb=a[m.j];
 for(int v:SUC[A]){int p=s.pos[v];if(p>m.i&&p<=m.j)return false;}
 for(int v:PRE[Bb]){int p=s.pos[v];if(p>=m.i&&p<m.j)return false;}
 return true;
}
static inline bool feasible(const State&s,const Mv&m){
 const int*a=s.arr.data();
 if(m.type==0){
  int i=m.i,j=m.j,k=m.k,sh=k-j,ls=j-i+1;
  for(int t=i;t<=j;t++)if(t+sh>HI[a[t]]){FS[0]++;return false;}
  if(!precOkFwd(s,i,j,k)){FS[1]++;return false;}
  for(int t=j+1;t<=k;t++)if(t-ls<LO[a[t]]){FS[2]++;if(HI[a[t]]-LO[a[t]]<3)FS[3]++;return false;}
 }else if(m.type==1){
  int i=m.i,j=m.j,k=m.k,sh=i-k,ls=j-i+1;
  for(int t=i;t<=j;t++)if(t-sh<LO[a[t]]){FS[0]++;return false;}
  if(!precOkBwd(s,i,j,k)){FS[1]++;return false;}
  for(int t=k;t<i;t++)if(t+ls>HI[a[t]]){FS[2]++;if(HI[a[t]]-LO[a[t]]<3)FS[3]++;return false;}
 }else if(m.type==3){
  int n1=m.j-m.i+1,n2=m.l-m.k+1,nm=m.k-m.j-1;
  for(int t=m.i;t<=m.j;t++)if(t+n2+nm>HI[a[t]])return false;
  for(int t=m.k;t<=m.l;t++)if(t-n1-nm<LO[a[t]])return false;
  if(!precOnly(s,m))return false;
  int sh=n2-n1;if(sh)for(int t=m.j+1;t<m.k;t++){int q=t+sh;if(q<LO[a[t]]||q>HI[a[t]])return false;}
 }else{
  int i=m.i,j=m.j;int A=a[i],Bb=a[j];
  if(j>HI[A]||i<LO[Bb])return false;
  for(int v:SUC[A]){int p=s.pos[v];if(p>i&&p<=j)return false;}
  for(int v:PRE[Bb]){int p=s.pos[v];if(p>=i&&p<j)return false;}
 }
 return true;
}
static vector<int> tmpv;
static void apply(State&s,const Mv&m,const D&d){
 int*a=s.arr.data();
 if(m.type==0){
  int i=m.i,j=m.j,k=m.k,ls=j-i+1;
  tmpv.assign(a+i,a+j+1);
  memmove(a+i,a+j+1,sizeof(int)*(k-j));
  memcpy(a+k-ls+1,tmpv.data(),sizeof(int)*ls);
  s.refresh(i,k);
 }else if(m.type==1){
  int i=m.i,j=m.j,k=m.k,ls=j-i+1;
  tmpv.assign(a+i,a+j+1);
  memmove(a+k+ls,a+k,sizeof(int)*(i-k));
  memcpy(a+k,tmpv.data(),sizeof(int)*ls);
  s.refresh(k,j);
 }else if(m.type==3){
  tmpv.assign(a+m.i,a+m.l+1);int n1=m.j-m.i+1,n2=m.l-m.k+1,nm=m.k-m.j-1;int*w=a+m.i;
  memcpy(w,tmpv.data()+(m.k-m.i),sizeof(int)*n2);memcpy(w+n2,tmpv.data()+n1,sizeof(int)*nm);memcpy(w+n2+nm,tmpv.data(),sizeof(int)*n1);
  s.refresh(m.i,m.l);
 }else{
  swap(a[m.i],a[m.j]);s.refresh(m.i,m.j);
 }
 s.G+=d.dG;s.E+=d.dE;s.C+=d.dC;
#ifdef V92_CHECK
 {State t;t.arr=s.arr;t.build();if(fabs(t.G-s.G)>1e-2||t.C!=s.C||fabs(t.E-s.E)>1e-2||t.PL!=s.PL||t.pos!=s.pos){fprintf(stderr,"MISMATCH type %d i %d j %d k %d dG %f %f dC %lld %lld\n",m.type,m.i,m.j,m.k,t.G-s.G,d.dG,t.C-s.C,d.dC);exit(3);}}
#endif
}

static int LMAX=8;
// propose a move; returns false if degenerate
static double INV,PRICE=1.0;
static inline double dlOf(const D&d){double x=d.dG*INV;return x-0.5*x*x-PRICE*(double)d.dC/(double)B-0.002*d.dE;}
static int BESTOF=1,LSCAN=8,P3=400,PX=300,LX=4;
// propose a move with its delta; returns false if degenerate
static inline bool propose(const State&s,Mv&m,D&dd){
 const int*a=s.arr.data();
 uint64_t r=rng.next();
 int t=(int)(r&1023);
 if(t<P3){
  // sequential 3-opt: break (a,a'), add a->b' and c->a' from candidate lists
  int i=1+rng.range(N-1);int A=a[i],A2=a[i+1];
  int q=s.pos[CO[A*K+rng.range(K)]];
  int c=CI[A2*K+rng.range(K)];int rc=s.pos[c];
  if(q>i+1){ if(rc<q)return false; m={0,i+1,q-1,rc}; }
  else if(q<i){ if(rc<q||rc>=i)return false; m={1,rc+1,i,q}; }
  else return false;
  dd=evalMove(s,m);return true;
 }
 t=(int)((r>>12)&1023);
 if(t<PX){
  // segment exchange anchored on a new edge a[i-1]->c (c starts S2) or a[k-1]->a[i]
  int i=2+rng.range(N-1);
  int n2=1+rng.range(LX),n1=max(1,n2+rng.range(3)-1);
  int k;
  if((r>>22)&1){k=s.pos[CO[a[i-1]*K+rng.range(K)]];}
  else{k=s.pos[CI[a[i]*K+rng.range(K)]]+1;}
  int j=i+n1-1,l=k+n2-1;
  if(k<=j+1||l>N)return false;
  m={3,i,j,k,l};dd=evalMove(s,m);return true;
 }
 t=(int)((r>>32)&1023);
 if(t<700){
  // anchor a new candidate edge, then pick the best segment length
  bool outSide=(r>>10)&1;
  int i0=1+rng.range(N);
  double bestDl=-1e300;bool any=false;
  int lm=LSCAN;
  if(outSide){
   // segment ends at j=i0; want a[j]->c, segment [i..j] placed before c
   int j=i0;int c=CO[a[j]*K+rng.range(K)];int pc=s.pos[c];
   if(pc==j+1)return false;
   int lo=max(1,j-lm+1);if(pc<=j)lo=max(lo,pc+1);
   int cnt=j-lo+1;if(cnt<=0)return false;
   int tries=BESTOF?min(cnt,BESTOF):1;
   for(int q=0;q<tries;q++){
    int i=(tries>=cnt)?j-q:j-rng.range(cnt);
    Mv mm=pc>j?Mv{0,i,j,pc-1}:Mv{1,i,j,pc};
    D d=evalMove(s,mm);double dl=dlOf(d);
    if(dl>bestDl){bestDl=dl;m=mm;dd=d;any=true;}
   }
  }else{
   int i=i0;int c=CI[a[i]*K+rng.range(K)];int pc=s.pos[c];
   if(pc==i-1)return false;
   int hi=min(N,i+lm-1);if(pc>=i)hi=min(hi,pc-1);
   int cnt=hi-i+1;if(cnt<=0)return false;
   int tries=BESTOF?min(cnt,BESTOF):1;
   for(int q=0;q<tries;q++){
    int j=(tries>=cnt)?i+q:i+rng.range(cnt);
    Mv mm=pc>j?Mv{0,i,j,pc}:Mv{1,i,j,pc+1};
    D d=evalMove(s,mm);double dl=dlOf(d);
    if(dl>bestDl){bestDl=dl;m=mm;dd=d;any=true;}
   }
  }
  return any;
 }else if(t<900){
  int i=2+rng.range(N-1);
  int c=CO[a[i-1]*K+rng.range(K)];int pc=s.pos[c];
  if(pc==i)return false;
  int x=min(i,pc),y=max(i,pc);m={2,x,y,0};dd=evalMove(s,m);return true;
 }else{
  int i=1+rng.range(N);int len=1+rng.range(3);int j=min(N,i+len-1);
  int dist=1+rng.range(30);
  if((r>>10)&1){int k=j+dist;if(k>N)return false;m={0,i,j,k};}
  else{int k=i-dist;if(k<1)return false;m={1,i,j,k};}
  dd=evalMove(s,m);return true;
 }
}

// greedy edge matching into path fragments, fragments ordered by window centre
static void greedyStart(State&s){
 vector<pair<float,int>> e;e.reserve((size_t)N*K);
 for(int a=0;a<N;a++)for(int t=0;t<K;t++){int b=CO[a*K+t];e.push_back({-(float)(gg(a,b)/(Qsum+70.0*(N-1))-0.002*rr(a,b)),a*N+b});}
 sort(e.begin(),e.end());
 vector<int> nx(N,-1),pv(N,-1),uf(N);for(int i=0;i<N;i++)uf[i]=i;
 auto fd=[&](int x){while(uf[x]!=x)x=uf[x]=uf[uf[x]];return x;};
 for(auto&pr:e){int a=pr.second/N,b=pr.second%N;if(nx[a]>=0||pv[b]>=0)continue;int ra=fd(a),rb=fd(b);if(ra==rb)continue;nx[a]=b;pv[b]=a;uf[ra]=rb;}
 vector<pair<double,int>> fr;
 for(int a=0;a<N;a++)if(pv[a]<0){double c=0;int n=0;for(int x=a;x>=0;x=nx[x]){c+=0.5*(LO[x]+HI[x]);n++;}fr.push_back({c/n,a});}
 sort(fr.begin(),fr.end());
 s.arr.assign(N+2,N);int k=1;
 for(auto&f:fr)for(int x=f.second;x>=0;x=nx[x])s.arr[k++]=x;
 s.build();
}
// window-aware greedy matching: fragments keep a non-empty start window; scheduled by EDF on fragments
static bool greedyStart2(State&s,int KK){
 vector<pair<float,int>> e;e.reserve((size_t)N*KK);
 double w=1.0/(Qsum+70.0*(N-1));
 for(int a=0;a<N;a++){
  vector<pair<float,int>> v;for(int b=0;b<N;b++)if(b!=a&&LO[b]<=HI[a]+1&&HI[b]>=LO[a]+1)v.push_back({-(float)(gg(a,b)*w-0.002*rr(a,b)),b});
  int kk=min<int>(KK,v.size());partial_sort(v.begin(),v.begin()+kk,v.end());for(int t=0;t<kk;t++)e.push_back({v[t].first,a*N+v[t].second});
 }
 sort(e.begin(),e.end());
 vector<int> nx(N,-1),pv(N,-1),hd(N),tl(N),ln(N,1),sl(N),sh(N);
 for(int i=0;i<N;i++){hd[i]=tl[i]=i;sl[i]=LO[i];sh[i]=HI[i];}
 // fragment id = head agent; hd[x] for tails/heads maintained lazily via find on head
 vector<int> head(N);for(int i=0;i<N;i++)head[i]=i;
 auto H=[&](int x){while(head[x]!=x)x=head[x]=head[head[x]];return x;};
 for(auto&pr:e){int a=pr.second/N,b=pr.second%N;if(nx[a]>=0||pv[b]>=0)continue;
  int A=H(a),Bh=H(b);if(A==Bh)continue; // a is tail of A, b is head of B
  int la=ln[A];int nlo=max(sl[A],sl[Bh]-la),nhi=min(sh[A],sh[Bh]-la);if(nlo>nhi)continue;
  // precedence inside merged chain: reject if some member of B must precede a member of A
  bool bad=false;
  if(M){for(int x=Bh;x>=0&&!bad;x=nx[x])for(int v:SUC[x])if(H(v)==A){bad=true;break;}}
  if(bad)continue;
  nx[a]=b;pv[b]=a;head[Bh]=A;ln[A]+=ln[Bh];sl[A]=nlo;sh[A]=nhi;
 }
 vector<int> fr;for(int a=0;a<N;a++)if(pv[a]<0)fr.push_back(a);
 // EDF over fragments by start deadline
 vector<char> used(fr.size(),0);s.arr.assign(N+2,N);int p=1;
 vector<int> placedPos(N,0);
 while(p<=N){
  int bi=-1;
  for(size_t f=0;f<fr.size();f++)if(!used[f]){int h=fr[f];if(sl[h]>p)continue;
   // precedence: all predecessors of members outside the fragment must be placed
   bool ok=true;for(int x=h;x>=0&&ok;x=nx[x])for(int u:PRE[x])if(!placedPos[u]&&H(u)!=h){ok=false;break;}
   if(!ok)continue;
   if(bi<0||sh[h]<sh[fr[bi]])bi=(int)f;}
  if(bi<0)return false;
  int h=fr[bi];if(sh[h]<p)return false;used[bi]=1;
  for(int x=h;x>=0;x=nx[x]){s.arr[p]=x;placedPos[x]=p;p++;}
 }
 s.build();
 for(int k=1;k<=N;k++)if(vio(s.arr[k],k))return false;
 for(int u=0;u<N;u++)for(int v:SUC[u])if(s.pos[u]>=s.pos[v])return false;
 return true;
}
// nearest-neighbour construction that keeps every deadline satisfiable
static bool nnStart(State&s,int first){
 double w=1.0/(Qsum+70.0*(N-1));
 vector<int> cnt(N+2,0),indeg(N,0);vector<char> used(N,0);
 for(int a=0;a<N;a++)cnt[HI[a]]++;
 for(int u=0;u<N;u++)for(int v:SUC[u])indeg[v]++;
 s.arr.assign(N+2,N);int prev=N;
 for(int p=1;p<=N;p++){
  // tightest deadline D: smallest d with #unplaced(hi<=d) == d-p+1
  int D=N,c=0;for(int d=p;d<=N;d++){c+=cnt[d];if(c>d-p+1)return false;if(c==d-p+1){D=d;break;}}
  int best=-1;double bv=-1e300;
  if(p==1&&first>=0&&LO[first]<=1&&HI[first]<=D&&!indeg[first])best=first;
  else for(int b=0;b<N;b++){
   if(used[b]||indeg[b]||LO[b]>p||HI[b]>D)continue;
   double v=prev<N?gg(prev,b)*w-0.002*rr(prev,b):-(double)HI[b]*1e-9;
   if(v>bv){bv=v;best=b;}
  }
  if(best<0)return false;
  used[best]=1;cnt[HI[best]]--;s.arr[p]=best;prev=best;for(int v:SUC[best])indeg[v]--;
 }
 s.build();
 for(int k=1;k<=N;k++)if(vio(s.arr[k],k))return false;
 return true;
}
static State BEST;static double bestScore=-1e18;

// move violated agents back inside their windows, strictly reducing total violation
static bool windowRepair(State&s){
 for(int round=0;round<50;round++){
  int V=0;vector<int> bad;for(int k=1;k<=N;k++){int v=vio(s.arr[k],k);if(v){V+=v;bad.push_back(k);}}
  if(!V)return true;
  bool prog=false;
  for(int pk:bad){
   int a=s.arr[pk];int p=s.pos[a];if(!vio(a,p))continue;
   Mv bestM{};D bestD{};int bdv=0;double bdl=-1e300;
   for(int q=LO[a];q<=HI[a];q++){
    if(q==p)continue;
    Mv m=q>p?Mv{0,p,p,q}:Mv{1,p,p,q};
    if(!precOnly(s,m))continue;
    int dv=dvS(s,m)+dvX(s,m);if(dv>=0)continue;
    D d=evalMove(s,m);if(s.C+d.dC>B)continue;double dl=dlOf(d);
    if(dv<bdv||(dv==bdv&&dl>bdl)){bdv=dv;bdl=dl;bestM=m;bestD=d;}
   }
   for(int q=max(1,LO[a]-0);q<=min(N,HI[a]);q++){
    if(q==p)continue;
    Mv m{2,min(p,q),max(p,q),0};
    if(!precOnly(s,m))continue;
    int dv=dvS(s,m);if(dv>=0)continue;
    D d=evalMove(s,m);if(s.C+d.dC>B)continue;double dl=dlOf(d);
    if(dv<bdv||(dv==bdv&&dl>bdl)){bdv=dv;bdl=dl;bestM=m;bestD=d;}
   }
   if(bdv<0){apply(s,bestM,bestD);INV=1.0/(Qsum+s.G);prog=true;}
  }
  if(!prog)return false;
 }
 int V=0;for(int k=1;k<=N;k++)V+=vio(s.arr[k],k);return V==0;
}

static int CHAIN=1;static double CF=3.0;static int CLEN=3,CDEPTH=2;
static inline Mv inverseOf(const Mv&m){
 if(m.type==0){int ls=m.j-m.i+1;return Mv{1,m.k-ls+1,m.k,m.i};}
 if(m.type==1){int ls=m.j-m.i+1;return Mv{0,m.k,m.k+ls-1,m.j};}
 if(m.type==3){int n1=m.j-m.i+1,n2=m.l-m.k+1;return Mv{3,m.i,m.i+n2-1,m.l-n1+1,m.l};}
 return m;
}
static inline int junctions(const Mv&m,int*q){
 if(m.type==0){int ls=m.j-m.i+1;q[0]=m.i-1;q[1]=m.k-ls;q[2]=m.k;return 3;}
 if(m.type==1){int ls=m.j-m.i+1;q[0]=m.k-1;q[1]=m.k+ls-1;q[2]=m.j;return 3;}
 if(m.type==3){int n1=m.j-m.i+1,n2=m.l-m.k+1;q[0]=m.i-1;q[1]=m.i+n2-1;q[2]=m.l-n1;q[3]=m.l;return 4;}
 q[0]=m.i-1;q[1]=m.i;q[2]=m.j-1;q[3]=m.j;return 4;
}
// segment move anchored on new edge: outSide -> a[j]->c with segment ending at j; else c->a[i] with segment starting at i
static inline bool buildSeg(const State&s,bool outSide,int at,int c,int len,Mv&m){
 int pc=s.pos[c];
 if(outSide){int j=at,i=j-len+1;if(i<1)return false;if(pc>=i&&pc<=j+1)return false;m=pc>j?Mv{0,i,j,pc-1}:Mv{1,i,j,pc};}
 else{int i=at,j=i+len-1;if(j>N)return false;if(pc>=i-1&&pc<=j)return false;m=pc>j?Mv{0,i,j,pc}:Mv{1,i,j,pc+1};}
 return true;
}
// best follow-up move around the junctions created by m1 (already applied)
static inline bool bestRepair(const State&s,const Mv&m1,double W,int SOFT,Mv&bm,D&bd,double&be){
 const int*a=s.arr.data();int q[4];int nq=junctions(m1,q);be=-1e300;bool any=false;
 for(int h=0;h<nq;h++){
  int x=q[h];if(x<1||x>=N)continue;
  for(int side=0;side<2;side++){
   int at=side?x:x+1;int u=a[at];
   const int*cl=side?&CO[u*K]:&CI[u*K];
   for(int t=0;t<K;t++){
    int len=1+rng.range(CLEN);Mv m;
    if(!buildSeg(s,side,at,cl[t],len,m))continue;
    D d=evalMove(s,m);double e=dlOf(d);if(SOFT)e-=W*dvS(s,m);
    if(e>be){be=e;bm=m;bd=d;any=true;}
   }
  }
 }
 return any;
}
static int PHB=0,HBLEN=3;static long nHB=0,nHBmove=0;
// heat-bath relocation of one segment over candidate-anchored insertion points (stay included)
static bool heatBathMove(State&s,double T,double W,int SOFT,double&dlOut,int&dvOut,Mv&mOut,D&dOut){
 const int*a=s.arr.data();
 int i=1+rng.range(N);int len=1+rng.range(HBLEN);int j=i+len-1;if(j>N)return false;
 static Mv ms[64];static D ds[64];static double es[64];static int dvs[64];int n=0;
 int f=a[i],l=a[j];
 for(int side=0;side<2;side++){
  const int*cl=side?&CO[l*K]:&CI[f*K];
  for(int t=0;t<K;t++){
   int c=cl[t];int pc=s.pos[c];Mv m;
   if(side){ if(pc>=i&&pc<=j+1)continue; m=pc>j?Mv{0,i,j,pc-1}:Mv{1,i,j,pc}; }
   else { if(pc>=i-1&&pc<=j)continue; m=pc>j?Mv{0,i,j,pc}:Mv{1,i,j,pc+1}; }
   int dv=SOFT?dvS(s,m):0;
   if(!SOFT){bool ok=true;if(m.type==0){int sh=m.k-m.j;for(int t2=i;t2<=j;t2++)if(t2+sh>HI[a[t2]]){ok=false;break;}}else{int sh=m.i-m.k;for(int t2=i;t2<=j;t2++)if(t2-sh<LO[a[t2]]){ok=false;break;}}if(!ok)continue;}
   D d=evalMove(s,m);double e=dlOf(d)-W*dv;
   ms[n]=m;ds[n]=d;es[n]=e;dvs[n]=dv;n++;
  }
 }
 if(!n)return false;
 nHB++;
 double mx=0;for(int t=0;t<n;t++)mx=max(mx,es[t]);
 double z=exp(-mx/T),w[64];for(int t=0;t<n;t++){w[t]=exp((es[t]-mx)/T);z+=w[t];}
 double u=rng.uni()*z;if(u<exp(-mx/T))return false; // stay
 u-=exp(-mx/T);int pick=n-1;for(int t=0;t<n;t++){if(u<w[t]){pick=t;break;}u-=w[t];}
 mOut=ms[pick];dOut=ds[pick];dlOut=dlOf(dOut);dvOut=dvs[pick];
 return true;
}
static int SOFTF=1;static long RPMASK=65535;static double RPFROM=0.2;static double SOFTEND=0.6;static double W0=2e-4,W1=2e-2;
static void anneal(State&s,double tEnd,double T0,double T1,int SOFT){
 double tStart=elapsed();
 INV=1.0/(Qsum+s.G);double T=T0,W=SOFT?W0:0;
 int V=0;for(int k=1;k<=N;k++)V+=vio(s.arr[k],k);
 double cur=s.score();
 long it=0,nPass=0,nBud=0,nInf=0,nAcc=0,nProp=0,nChain=0,nChainOk=0;
 while(true){
  if((it&255)==0){
   double now=elapsed();if(now>=tEnd)break;
   double f=(now-tStart)/(tEnd-tStart);
   T=T0*pow(T1/T0,f);
   if(SOFT){W=W0*pow(W1/W0,min(1.0,f/SOFTEND));
    if(V>0&&(it&RPMASK)==0){
     if(f>SOFTEND){if(windowRepair(s)){V=0;cur=s.score();INV=1.0/(Qsum+s.G);if(cur>bestScore&&s.C<=B){bestScore=cur;BEST=s;}}else{V=0;for(int k=1;k<=N;k++)V+=vio(s.arr[k],k);cur=s.score();INV=1.0/(Qsum+s.G);}}
     else if(f>RPFROM){static State tmp;tmp=s;double i0=INV;if(windowRepair(tmp)){double sc=tmp.score();if(sc>bestScore&&tmp.C<=B){bestScore=sc;BEST=tmp;}}INV=i0;}
    }
   }
  }
  it++;
  if(PHB&&(int)(rng.next()&1023)<PHB){
   Mv m;D d;double dl;int dv;
   if(!heatBathMove(s,T,W,SOFT,dl,dv,m,d))continue;
   if(SOFT){if(!precOnly(s,m))continue;int dx=dvX(s,m);if(dx>0&&rng.uni()>=exp(-W*dx/T))continue;dv+=dx;}
   else if(!feasible(s,m))continue;
   if(s.C+d.dC>B)continue;
   apply(s,m,d);INV=1.0/(Qsum+s.G);cur+=dl;V+=dv;nHBmove++;
   if(V==0&&cur>bestScore+1e-12){double ex=s.score();cur=ex;if(ex>bestScore){bestScore=ex;BEST=s;}}
   continue;
  }
  Mv m;D d;if(!propose(s,m,d))continue;nProp++;
  double dl=dlOf(d);
  double thr=T*log(rng.uni()+1e-300);
  if(dl<thr){
   if(!CHAIN||dl<-CF*T)continue;
   // ejection chain of depth 2: apply m1 tentatively, look for the best follow-up
   int dv1=SOFT?dvS(s,m):0;double e1=dl-W*dv1;if(e1<-CF*T)continue;
   if(SOFT?!precOnly(s,m):!feasible(s,m))continue;
   if(SOFT)dv1+=dvX(s,m);e1=dl-W*dv1;
   apply(s,m,d);double inv0=INV;INV=1.0/(Qsum+s.G);
   static Mv stM[16];static D stD[16];int depth=0;stM[depth]=m;stD[depth]=d;depth++;
   double tot=e1;int dvTot=dv1;double dlTot=dl;bool ok=false;nChain++;
   Mv last=m;
   while(depth<CDEPTH){
    Mv m2;D d2;double e2;
    if(!bestRepair(s,last,W,SOFT,m2,d2,e2))break;
    if(SOFT?!precOnly(s,m2):!feasible(s,m2))break;
    int dv2=0;if(SOFT){dv2=dvS(s,m2)+dvX(s,m2);e2=dlOf(d2)-W*dv2;}
    if(tot+e2<-CF*T*1.5)break;
    double dl2=dlOf(d2);
    apply(s,m2,d2);INV=1.0/(Qsum+s.G);
    stM[depth]=m2;stD[depth]=d2;depth++;tot+=e2;dvTot+=dv2;dlTot+=dl2;last=m2;
    if(tot>=thr&&s.C<=B){ok=true;break;}
   }
   if(ok){
    cur+=dlTot;V+=dvTot;nChainOk++;
    if(V==0&&cur>bestScore+1e-12){double ex=s.score();cur=ex;if(ex>bestScore&&s.C<=B){bestScore=ex;BEST=s;}}
   }else{
    while(depth>0){depth--;Mv im=inverseOf(stM[depth]);D id{-stD[depth].dG,-stD[depth].dE,-stD[depth].dC};apply(s,im,id);}
    INV=inv0;
   }
   continue;
  }
  int dv;
  if(SOFT){
   dv=dvS(s,m);if(dl-W*dv<thr)continue;
   int dx=dvX(s,m);dv+=dx;if(dl-W*dv<thr)continue;
  }else dv=0;
  nPass++;
  if(s.C+d.dC>B){nBud++;continue;}
  if(SOFT?!precOnly(s,m):!feasible(s,m)){nInf++;continue;}
  nAcc++;
  apply(s,m,d);INV=1.0/(Qsum+s.G);cur+=dl;V+=dv;
  if(V==0&&cur>bestScore+1e-12){
   double ex=s.score();cur=ex;
   if(ex>bestScore){bestScore=ex;BEST=s;}
  }
 }
 if(getenv("V92_VERBOSE"))fprintf(stderr,"it %ld prop %ld pass %ld bud %ld inf %ld acc %ld chain %ld/%ld best %.6f V %d FS %ld %ld %ld %ld HB %ld/%ld\n",it,nProp,nPass,nBud,nInf,nAcc,nChainOk,nChain,bestScore,V,FS[0],FS[1],FS[2],FS[3],nHBmove,nHB);
}

static void costRepair(State&s){
 // descend on token cost only until within budget
 double tEnd=TL*0.3;long it=0;
 while(s.C>B){
  if((++it&255)==0&&elapsed()>tEnd)break;
  Mv m;
  int i=1+rng.range(N);int len=1+rng.range(4);int j=min(N,i+len-1);int dist=1+rng.range(60);
  if(rng.next()&1){int k=j+dist;if(k>N)continue;m={0,i,j,k};}else{int k=i-dist;if(k<1)continue;m={1,i,j,k};}
  D d=evalMove(s,m);if(d.dC>=0)continue;if(!feasible(s,m))continue;apply(s,m,d);
 }
}

int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 CPU_BUDGET=getenv("ROUTE_TL")==nullptr;
 TL=atof(envs("ROUTE_TL","4.75"));
 rng=RNG(strtoull(envs("ROUTE_RNG","12345"),nullptr,10));
 LMAX=atoi(envs("V92_LMAX","8"));BESTOF=atoi(envs("V92_BESTOF","0"));LSCAN=atoi(envs("V92_LSCAN","8"));P3=atoi(envs("V92_P3","400"));PX=atoi(envs("V92_PX","300"));LX=atoi(envs("V92_LX","4"));PHB=atoi(envs("V92_PHB","0"));HBLEN=atoi(envs("V92_HBLEN","3"));K=atoi(envs("V92_K","10"));SOFTF=atoi(envs("V92_SOFT","0"));CHAIN=atoi(envs("V92_CHAIN","1"));CF=atof(envs("V92_CF","3"));CLEN=atoi(envs("V92_CLEN","3"));CDEPTH=atoi(envs("V92_CDEPTH","2"));RPMASK=atol(envs("V92_RPMASK","65535"));RPFROM=atof(envs("V92_RPFROM","0.2"));SOFTEND=atof(envs("V92_SOFTEND","0.7"));W0=atof(envs("V92_W0","2e-4"));W1=atof(envs("V92_W1","5e-2"));
 // read all
 {size_t cap=1<<24,n=0;ibuf=(char*)malloc(cap+1);size_t r;while((r=fread(ibuf+n,1,cap-n,stdin))>0){n+=r;if(n==cap){cap*=2;ibuf=(char*)realloc(ibuf,cap+1);}}ibuf[n]=0;ipos=0;}
 N=(int)readInt();L0=readInt();B=readInt();
 LEN.resize(N);PIN.resize(N);POUT.resize(N);Qv.resize(N);Qsum=0;
 for(int i=0;i<N;i++){Qv[i]=readMilli()/1000.0;Qsum+=Qv[i];LEN[i]=readInt();PIN[i]=readInt();POUT[i]=readInt();}
 GM.assign((size_t)(N+1)*(N+1),0);RM.assign((size_t)(N+1)*(N+1),0);
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)GM[(size_t)i*(N+1)+j]=readMilli()/1000.0f;
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)RM[(size_t)i*(N+1)+j]=readMilli()/1000.0f;
 for(int i=0;i<N;i++){GM[(size_t)i*(N+1)+i]=0;RM[(size_t)i*(N+1)+i]=0;}
 zeroVirtual();
 M=(int)readInt();SUC.assign(N,{});PRE.assign(N,{});
 for(int e=0;e<M;e++){int u=(int)readInt()-1,v=(int)readInt()-1;SUC[u].push_back(v);PRE[v].push_back(u);}
 LO.assign(N+1,1);HI.assign(N+1,N);
 for(int i=0;i<N;i++){LO[i]=(int)readInt();HI[i]=(int)readInt();}
 LO[N]=0;HI[N]=N+1;
 // tighten windows through precedence (topological order)
 {
  vector<int> indeg(N,0),ord;for(int u=0;u<N;u++)for(int v:SUC[u])indeg[v]++;
  for(int u=0;u<N;u++)if(!indeg[u])ord.push_back(u);
  for(size_t h=0;h<ord.size();h++){int u=ord[h];for(int v:SUC[u]){LO[v]=max(LO[v],LO[u]+1);if(--indeg[v]==0)ord.push_back(v);}}
  for(int h=(int)ord.size()-1;h>=0;h--){int u=ord[h];for(int v:SUC[u])HI[u]=min(HI[u],HI[v]-1);}
 }
 if(N==1){printf("1\n");return 0;}
 // candidate lists by linearised edge value
 double G0=70.0*(N-1);double w=1.0/(Qsum+G0);
 K=min(K,max(1,N-1));CO.assign(N*K,0);CI.assign(N*K,0);
 {
  // a directly before b needs positions k in [LO a,HI a], k+1 in [LO b,HI b]
  auto ok=[&](int a,int b){return LO[b]<=HI[a]+1&&HI[b]>=LO[a]+1;};
  vector<pair<double,int>> v;
  for(int a=0;a<N;a++){v.clear();for(int b=0;b<N;b++)if(b!=a&&ok(a,b))v.push_back({-(gg(a,b)*w-0.002*rr(a,b)),b});
   int kk=min<int>(K,v.size());partial_sort(v.begin(),v.begin()+kk,v.end());for(int t=0;t<K;t++)CO[a*K+t]=kk?v[t%kk].second:(a+1)%N;}
  for(int b=0;b<N;b++){v.clear();for(int a=0;a<N;a++)if(b!=a&&ok(a,b))v.push_back({-(gg(a,b)*w-0.002*rr(a,b)),a});
   int kk=min<int>(K,v.size());partial_sort(v.begin(),v.begin()+kk,v.end());for(int t=0;t<K;t++)CI[b*K+t]=kk?v[t%kk].second:(b+1)%N;}
 }
 State s;
 vector<double> key(N);for(int a=0;a<N;a++)key[a]=(double)LEN[a]/max<ll>(1,PIN[a]);
 if(!edf(s,key)){
  // fall back: plain deadline order
  vector<double> z(N,0);edf(s,z);
 }
 if(s.C>B)costRepair(s);
 BEST=s;bestScore=s.C<=B?s.score():-1e18;
 {int gm=atoi(envs("V92_GREEDY","0"));
  if(gm==1){State g;greedyStart(g);if(g.C<=B)s=g;}
  if(gm==3){State g;bool ok=nnStart(g,-1);if(getenv("V92_VERBOSE"))fprintf(stderr,"nn ok %d score %.6f C/B %.3f G %.1f\n",ok,ok?g.score():0,ok?(double)g.C/B:0,ok?g.G:0);if(ok&&g.C<=B){s=g;if(s.score()>bestScore){bestScore=s.score();BEST=s;}}}
  if(gm==2){State g;bool ok=greedyStart2(g,atoi(envs("V92_GK","5")));if(getenv("V92_VERBOSE"))fprintf(stderr,"greedy2 ok %d score %.6f C/B %.3f G %.1f\n",ok,ok?g.score():0,ok?(double)g.C/B:0,ok?g.G:0);if(ok&&g.C<=B){s=g;if(s.score()>bestScore){bestScore=s.score();BEST=s;}}}
 }
 double T0=atof(envs("V92_T0","1e-3")),T1=atof(envs("V92_T1","3e-6"));
 if(SOFTF){
  anneal(s,TL*0.97,T0,T1,1);
 }else anneal(s,TL*0.97,T0,T1,0);
 string out;out.reserve(N*5);
 for(int k=1;k<=N;k++){out+=to_string(BEST.arr[k]+1);out+=k<N?' ':'\n';}
 fputs(out.c_str(),stdout);
}
