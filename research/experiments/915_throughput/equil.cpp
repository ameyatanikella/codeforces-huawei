// Independent engine: annealing over adjacent-block exchanges with O(1) scoring.
#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <libproc.h>
#include <sys/resource.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static double IRATE=2e10;
static double now(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions/IRATE;}
static double env(const char*k,double d){auto p=getenv(k);return p?atof(p):d;}
static uint64_t sd=88172645463325252ull;
static inline uint64_t rn(){sd^=sd<<7;sd^=sd>>9;return sd*0x9E3779B97F4A7C15ull;}
static inline uint32_t rg(uint32_t n){return (uint32_t)(((rn()>>32)*n)>>32);}
static inline double ru(){return (rn()>>11)*0x1p-53;}
const int MX=512;
static int N,L0;static ll B;static double Q[MX],Qs;static int O[MX],I[MX],U[MX],lo_[MX],hi_[MX];
static float S[MX][MX],R[MX][MX],W[MX][MX];static ll xacc=0;
static vector<int> suc[MX],pre[MX];
static int K=12;
static uint16_t cn[MX][64],ci[MX][64];static int cnN[MX],ciN[MX];
static bitset<MX> desc[MX];
struct St{
 uint16_t p[MX+2];int16_t pos[MX];int PO[MX+1],PP[MX+1];int PD[MX+1];int16_t A[MX+16],Z[MX+16];double G,E;ll C;
 void build(){PO[0]=PP[0]=0;G=E=0;C=0;ll c=L0;for(int k=0;k<N;k++){int v=p[k];pos[v]=k;PO[k+1]=PO[k]+O[v];PP[k+1]=PP[k]+I[v];C+=I[v]*c+(ll)U[v]*O[v];c+=O[v];if(k)G+=S[p[k-1]][v],E+=R[p[k-1]][v];A[k]=k-lo_[v];Z[k]=hi_[v]-k;}p[N]=N;}
 double F()const{return log(Qs+G)-(double)C/B-.002*E;}
};
static St s,best;
static double qinv;
static void weights(){qinv=1/(Qs+s.G);for(int a=0;a<=N;a++)for(int b=0;b<=N;b++)W[a][b]=(a==N||b==N)?0:float(S[a][b]*qinv-.002*R[a][b]);}
static bool adj(int a,int b){return a!=b&&!desc[b][a]&&lo_[a]<hi_[b]&&!( [&]{for(int c:suc[a])if(c!=b&&desc[c][b])return true;return false;}());}
static void lists(){
 // dual prices from repeated relaxed bidding
 static double u[MX],v[MX];memset(u,0,sizeof u);memset(v,0,sizeof v);
 static bool ok[MX][MX];for(int a=0;a<N;a++)for(int b=0;b<N;b++)ok[a][b]=adj(a,b);
 for(int t=0;t<6;t++)for(int i=0;i<N;i++){double b1=-1e9,b2=-1e9;for(int j=0;j<N;j++){if(t%2?!ok[j][i]:!ok[i][j])continue;double q=t%2?W[j][i]-u[j]:W[i][j]-v[j];if(q>b1)b2=b1,b1=q;else if(q>b2)b2=q;}
  if(b1<-1e8)continue;if(b2<-1e8)b2=b1;double&x=t%2?v[i]:u[i];x=.5*x+.5*(.5*b1+.5*b2);}
 for(int a=0;a<N;a++){vector<pair<double,int>>x,y;for(int b=0;b<N;b++){if(ok[a][b])x.push_back({-(W[a][b]-.72*v[b]),b});if(ok[b][a])y.push_back({-(W[b][a]-.72*u[b]),b});}
  sort(x.begin(),x.end());sort(y.begin(),y.end());cnN[a]=min(K,(int)x.size());ciN[a]=min(K,(int)y.size());for(int i=0;i<cnN[a];i++)cn[a][i]=x[i].second;for(int i=0;i<ciN[a];i++)ci[a][i]=y[i].second;}
}
static inline int rmin(const int16_t*a,int i,int j){int m=32767;for(int k=i;k<j;k++)m=min<int>(m,a[k]);return m;}
int main(int c,char**v){
 if(getenv("IRATE"))IRATE=atof(getenv("IRATE"));double TL=env("ROUTE_TL",1.1)*.97;sd^=(uint64_t)env("ROUTE_RNG",1)*0x9E3779B97F4A7C15ull;for(int i=0;i<9;i++)rn();
 K=(int)env("K",10);
 if(scanf("%d%d%lld",&N,&L0,&B)!=3)return 1;for(int i=0;i<N;i++){if(scanf("%lf%d%d%d",Q+i,O+i,I+i,U+i)!=4)return 1;Qs+=Q[i];}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(scanf("%f",&S[i][j])!=1)return 1;for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(scanf("%f",&R[i][j])!=1)return 1;
 int M;if(scanf("%d",&M)!=1)return 1;vector<int>dg(N);for(int i=0;i<M;i++){int a,b;if(scanf("%d%d",&a,&b)!=2)return 1;a--;b--;suc[a].push_back(b);pre[b].push_back(a);dg[b]++;}
 for(int i=0;i<N;i++){if(scanf("%d%d",lo_+i,hi_+i)!=2)return 1;lo_[i]--;hi_[i]--;}
 vector<int>top;for(int i=0;i<N;i++)if(!dg[i])top.push_back(i);for(size_t i=0;i<top.size();i++)for(int x:suc[top[i]])if(!--dg[x])top.push_back(x);
 for(int i=N-1;i>=0;i--){int a=top[i];for(int x:suc[a]){desc[a]|=desc[x];desc[a][x]=1;hi_[a]=min(hi_[a],hi_[x]-1);}}for(int a:top)for(int x:suc[a])lo_[x]=max(lo_[x],lo_[a]+1);
 // transitive reduction
 for(int a=0;a<N;a++){vector<int>q;for(int x:suc[a]){bool red=false;for(int y:suc[a])if(y!=x&&desc[y][x])red=true;if(!red)q.push_back(x);}suc[a]=q;}
 for(int a=0;a<N;a++)pre[a].clear();for(int a=0;a<N;a++)for(int x:suc[a])pre[x].push_back(a);
 // start: earliest deadline first
 {vector<int>d(N);vector<char>dn(N);for(int a=0;a<N;a++)d[a]=pre[a].size();for(int k=0;k<N;k++){int b=-1;for(int a=0;a<N;a++)if(!dn[a]&&!d[a]&&lo_[a]<=k&&(b<0||hi_[a]<hi_[b]))b=a;if(b<0){for(int a=0;a<N;a++)if(!dn[a]&&!d[a]&&(b<0||lo_[a]<lo_[b]))b=a;}s.p[k]=b;dn[b]=1;for(int x:suc[b])d[x]--;}}

 if(getenv("INIT")){FILE*h=fopen(getenv("INIT"),"r");for(int i=0;i<N;i++){int v;if(fscanf(h,"%d",&v)!=1)return 1;s.p[i]=v-1;}fclose(h);}
 s.build();weights();
 const double scale=.001+38*min(.01,qinv);const double T0=env("T0",.38)*scale,T1=env("T1",.055)*scale;
 const double L0_=env("L0",.075)*scale,L1_=env("L1",2)*scale,GOAL=env("GOAL",.0105),CLOSE=env("CLOSE",.982),CS=env("CS",.1);const int CAP=(int)env("CAP",8);const int PX=(int)(env("PX",.4)*65536),PR=(int)(env("PR",.1)*65536);
 lists();
 static int16_t LK[MX+32],HK[MX+32],WT[MX+32];static int mul_[MX];for(int i=0;i<N;i++)mul_[i]=4;static int PD[MX+1];ll tot=0;
 auto dist=[&](int v,int k){return max({0,lo_[v]-k,k-hi_[v]});};
 auto fresh=[&]{PD[0]=0;for(int k=0;k<N;k++){int v=s.p[k];LK[k]=lo_[v]-k;HK[k]=k-hi_[v];WT[k]=mul_[v];PD[k+1]=PD[k]+WT[k]*dist(v,k);}tot=PD[N];};fresh();
 best=s;double bF=-1e9;if(!tot&&s.C<=B)bF=s.F();St start=s;
 static float LG[4096];for(int i=0;i<4096;i++)LG[i]=log((i+.5)/4096.);
 double t0=now(),T=T0,lam=L0_,ctl=1;ll it=0,ev=0,acc=0,feas=0,xacc=0,fs=0,fn=0;const double iB=1.0/B;const int EN=N;bool hard=false;
 static const int BAD=1<<28;
 auto shift=[&](int i,int j,int D)->int{int z=0,mx=0;for(int q=i;q<j;q++){int e=max(0,max(LK[q]-D,HK[q]+D));z+=e*WT[q];mx=max(mx,e);}return mx>CAP?BAD:z;};
 double nextList=.06;const double CTF=env("CTF",0);double mo=0,mf=0,mt=0;ll mn=0;static int ref[MX];if(getenv("REF")){FILE*h=fopen(getenv("REF"),"r");int u=-1,v;for(int i=0;i<N;i++){if(fscanf(h,"%d",&v)!=1)return 1;v--;if(u>=0)ref[u]=v;u=v;}ref[u]=-1;fclose(h);}
 if(getenv("COV")){int h[6]={};for(int k=0;k+1<N;k++){int a=s.p[k],b=s.p[k+1],r1=99,r2=99;for(int i=0;i<cnN[a];i++)if(cn[a][i]==b)r1=i;for(int i=0;i<ciN[b];i++)if(ci[b][i]==a)r2=i;int r=min(r1,r2);h[r<3?0:r<6?1:r<10?2:r<20?3:r<60?4:5]++;}
  fprintf(stderr,"link rank <3:%d <6:%d <10:%d <20:%d <60:%d none:%d F %.6f\n",h[0],h[1],h[2],h[3],h[4],h[5],s.F());return 0;}
 for(;;it++){
  if(!(it&1023)){double f=(now()-t0)/(TL-t0);if(f>=1)break;T=T0*pow(T1/T0,f);if(CTF>0){T=CTF*scale;if(f>.5&&!(it&16383)){double o=0;for(int k=0;k+1<N;k++)o+=ref[s.p[k]]==s.p[k+1];mo+=o/(N-1);mf+=s.F();mt+=tot;mn++;}}
   fs+=tot==0;fn++;
   if(!(it&16383)){if(it){if(!hard){ctl=clamp(ctl*exp(CS*(GOAL-(double)fs/fn)),.04,6.);if(getenv("TR")&&!(it&((1<<22)-1)))fprintf(stderr,"f %.2f T %.2e ctl %.2f feas %.3f tot %lld F %.5f best %.5f acc %lld\n",f,T,ctl,(double)fs/fn,tot,s.F(),bF,acc);}fs=fn=0;}
    if(!(it&131071)){for(int k=0;k<N;k++){int&w=mul_[s.p[k]];w=clamp(w+(dist(s.p[k],k)?2:-1),4,20);}fresh();}}
   if(f<CLOSE||CTF>0){double u=f/CLOSE;lam=.25*L0_*ctl*pow(L1_/L0_,CTF>0?.25:u*u);}
   else if(!hard){hard=true;if(tot){s=best;fresh();}lam=1e3;}
   if(!(it&((1<<18)-1))||f>nextList){s.build();weights();if(f>nextList)lists(),nextList+=.12;}}
  int i1,i2,j1,j2;uint64_t r=rn();
  {int kind=r&65535;r>>=16;
   if(kind<PR){int i=(r&1023)*N>>10;r>>=10;int x=1+((r&255)*4>>8),y=1+((r>>8&255)*(1<<((r>>16&3)+1))>>8);if(r>>20&1)swap(x,y);i1=i;i2=j1=i+x;j2=i2+y;if(j2>N)continue;}
   else{
    int a=(r&1023)*(N+1)>>10;r>>=10;int b,pa;
    if(a==N){pa=-1;b=rg(N);}else{pa=s.pos[a];if(!cnN[a])continue;int z=min((r&65535)*cnN[a]>>16,((r>>16)&65535)*cnN[a]>>16);b=cn[a][z];}
    int pb=s.pos[b];if(pb==pa+1||pb==pa)continue;r=rn();
    if(kind<PR+PX){
     int L=1+(((r&65535)*(1<<(1+(r>>16&3))))>>16),L2=L;int q=r>>18&15;if(q<2)L2+=(q&1)?1:-1;else if(q<4)L2=1+(((r>>40&65535)*8)>>16);if(L2<1)continue;r>>=24;
     if(r&1){if(pa+1<pb)i1=pa+1,i2=i1+L,j1=pb,j2=pb+L2;else i1=pb,i2=pb+L,j1=pa+1,j2=j1+L2;}
     else{if(pa<0||pb==0)continue;if(pa<pb-1)i2=pa+1,i1=i2-L,j2=pb,j1=j2-L2;else i2=pb,i1=i2-L,j2=pa+1,j1=j2-L2;}
     if(i1<0||i2>j1||j2>N)continue;
    }else{int i,j,k;
     if(pb>pa){i=pa+1;j=pb;int m=r&3;
      if(m==0){int x=s.p[i];if(!ciN[x])continue;k=s.pos[ci[x][((r>>8)&65535)*ciN[x]>>16]]+1;if(k<=j)continue;}
      else if(m==1){int x=s.p[j-1];if(!cnN[x])continue;k=s.pos[cn[x][((r>>8)&65535)*cnN[x]>>16]];if(k<=j)continue;}
      else{int L=1<<(1+((r>>2)&3)*(m-1));k=j+1+((r>>24&65535)*L>>16);if(k>N)continue;}
     }else{i=pb;k=pa+1;int m=r&7;
      if(m<2){int x=i?s.p[i-1]:N;if(x==N||!cnN[x])continue;j=s.pos[cn[x][((r>>8)&65535)*cnN[x]>>16]];if(j<=i||j>=k)continue;}
      else if(m<4){int x=s.p[k];if(k==N||!ciN[x])continue;j=s.pos[ci[x][((r>>8)&65535)*ciN[x]>>16]]+1;if(j<=i||j>=k)continue;}
      else{int L=1<<(1+((r>>3)&3));int d=1+((r>>24&65535)*L>>16);j=m<6?i+d:k-d;if(j<=i||j>=k)continue;}
     }i1=i;i2=j1=j;j2=k;}
   }}
  ++ev;const int p0=i1?s.p[i1-1]:EN,p1=s.p[j2],x0=s.p[i1],x1=s.p[i2-1],y0=s.p[j1],y1=s.p[j2-1];const bool e=i2==j1;const int m0=s.p[i2],m1=s.p[j1-1];
  auto six=[&](auto&M)->double{return e?(double)M[p0][y0]+M[y1][x0]+M[x1][p1]-M[p0][x0]-M[x1][y0]-M[y1][p1]:(double)M[p0][y0]+M[y1][m0]+M[m1][x0]+M[x1][p1]-M[p0][x0]-M[x1][m0]-M[m1][y0]-M[y1][p1];};
  double d=six(W);const ll Ox=s.PO[i2]-s.PO[i1],Oy=s.PO[j2]-s.PO[j1],Om=s.PO[j1]-s.PO[i2],Px=s.PP[i2]-s.PP[i1],Py=s.PP[j2]-s.PP[j1],Pm=s.PP[j1]-s.PP[i2];
  const ll dc=Px*(Oy+Om)-Py*(Ox+Om)+Pm*(Oy-Ox);d-=dc*iB;
  const int was=PD[j2]-PD[i1];const double thr=T*LG[rn()>>52];
  if(d+lam*was<thr)continue;
  ++feas;const int X=i2-i1,Y=j2-j1,MM=j1-i2;
  int now_=shift(i1,i2,Y+MM);if(now_>=BAD||d+lam*(was-now_)<thr)continue;
  now_+=shift(j1,j2,-X-MM);if(now_>=BAD||d+lam*(was-now_)<thr)continue;
  if(X!=Y&&MM){now_+=shift(i2,j1,Y-X);if(now_>=BAD||d+lam*(was-now_)<thr)continue;}
  else if(MM)now_+=PD[j1]-PD[i2],now_=now_;
  if(d+lam*(was-now_)<thr)continue;
  bool ok=true;
  if(e&&X>Y){for(int q=j1;q<j2&&ok;q++)for(int x:pre[s.p[q]])if(s.pos[x]>=i1&&s.pos[x]<j1){ok=false;break;}}
  else{for(int q=i1;q<i2&&ok;q++)for(int x:suc[s.p[q]])if(s.pos[x]>=i2&&s.pos[x]<j2){ok=false;break;}
   if(MM)for(int q=j1;q<j2&&ok;q++)for(int x:pre[s.p[q]])if(s.pos[x]>=i2&&s.pos[x]<j1){ok=false;break;}}
  if(!ok)continue;
  ++acc;xacc+=!e;s.G+=six(S);s.E+=six(R);s.C+=dc;
  static uint16_t tmp[MX];int n=0;for(int q=j1;q<j2;q++)tmp[n++]=s.p[q];for(int q=i2;q<j1;q++)tmp[n++]=s.p[q];for(int q=i1;q<i2;q++)tmp[n++]=s.p[q];
  const int delta=now_-was;tot+=delta;
  for(int q=i1,z=0;q<j2;q++,z++){int v=s.p[q]=tmp[z];s.pos[v]=q;s.PO[q+1]=s.PO[q]+O[v];s.PP[q+1]=s.PP[q]+I[v];LK[q]=lo_[v]-q;HK[q]=q-hi_[v];WT[q]=mul_[v];PD[q+1]=PD[q]+WT[q]*max(0,max<int>(LK[q],HK[q]));}
  if(delta)for(int q=j2;q<N;q++)PD[q+1]+=delta;
  if(!tot&&s.C<=B){double f=s.F();if(f>bF)bF=f,best=s;}
 }
 if(CTF>0){printf("T %.2f overlap %.3f meanF %.5f pen %.0f acc%% %.2f\n",CTF,mo/mn,mf/mn,mt/mn,100.*acc/ev);return 0;}
 for(int i=0;i<N;i++)printf("%d%c",best.p[i]+1,i==N-1?'\n':' ');
 if(getenv("CHK")){fresh();ll t1=tot;St q=s;q.build();fprintf(stderr,"chk %lld %lld | %lld %lld | %.6f %.6f\n",t1,(ll)PD[N],s.C,q.C,s.G,q.G);}
 if(getenv("STAT"))fprintf(stderr,"iters %lld ev %lld passed %lld acc %lld xacc %lld ctl %.2f end %.6f F %.6f instr/ev %.0f\n",it,ev,feas,acc,xacc,ctl,s.F(),bF,(TL-t0)*IRATE/ev);
}
