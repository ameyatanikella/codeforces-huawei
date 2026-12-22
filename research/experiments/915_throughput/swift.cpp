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
static uint16_t cn[MX][32],ci[MX][32];static int cnN[MX],ciN[MX];
static bitset<MX> desc[MX];
struct St{
 uint16_t p[MX+2];int16_t pos[MX];int PO[MX+1],PP[MX+1];int16_t A[MX+16],Z[MX+16];double G,E;ll C;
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
 double T0=env("T0",1e-3),T1=env("T1",2e-5);K=(int)env("K",10);double PW=env("PW",0);const int XP=(int)env("XP",6);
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
 s.build();int bad=0;for(int k=0;k<N;k++)bad+=s.A[k]<0||s.Z[k]<0;if(bad)fprintf(stderr,"start violates %d\n",bad);
 weights();lists();best=s;double bF=s.F();
 double t0=now(),T=T0,cur=bF;ll it=0,ev=0,acc=0,feas=0;const double iB=1.0/B;const int EN=N;
 ll wmin=0;(void)PW;(void)wmin;
 for(;;it++){
  if(!(it&1023)){double f=(now()-t0)/(TL-t0);if(f>=1)break;T=T0*pow(T1/T0,f);
   if(!(it&((1<<20)-1))){s.build();weights();lists();cur=s.F();}}
  // blocks [i,j) and [j,k) exchange
  int i,j,k;uint64_t r=rn();int typ=r&15;r>>=4;
  if(typ<XP){ // X M Y -> Y M X, lengths equal or nearly so
   int a=(r&1023)*(N+1)>>10;r>>=10;int b,pa;
   if(a==N){pa=-1;b=rg(N);}else{pa=s.pos[a];if(!cnN[a])continue;int z=min((r&65535)*cnN[a]>>16,((r>>16)&65535)*cnN[a]>>16);b=cn[a][z];}
   int pb=s.pos[b];if(pb==pa+1)continue;r=rn();
   int L=1+(((r&65535)*(1<<(1+(r>>16&3))))>>16),L2=L;if((r>>18&15)<2)L2+=(r>>22&1)?1:-1;if(L2<1)continue;r>>=24;
   int i1,i2,j1,j2;
   if(r&1){if(pa+1<pb)i1=pa+1,i2=i1+L,j1=pb,j2=pb+L2;else i1=pb,i2=pb+L,j1=pa+1,j2=j1+L2;}
   else{ // align block ends: a ends one block, b follows the other
    if(pa<0||pb==0)continue;if(pa<pb-1)i2=pa+1,i1=i2-L,j2=pb,j1=j2-L2;else i2=pb,i1=i2-L,j2=pa+1,j1=j2-L2;}
   if(i1<0||i2>j1||j2>N)continue;
   ++ev;int m0=s.p[i2],m1=s.p[j1-1],p0=i1?s.p[i1-1]:EN,p1=s.p[j2],x0=s.p[i1],x1=s.p[i2-1],y0=s.p[j1],y1=s.p[j2-1];bool e=i2==j1;
   auto six=[&](auto&M)->double{return e?(double)M[p0][y0]+M[y1][x0]+M[x1][p1]-M[p0][x0]-M[x1][y0]-M[y1][p1]:(double)M[p0][y0]+M[y1][m0]+M[m1][x0]+M[x1][p1]-M[p0][x0]-M[x1][m0]-M[m1][y0]-M[y1][p1];};
   double d=six(W);ll Ox=s.PO[i2]-s.PO[i1],Oy=s.PO[j2]-s.PO[j1],Om=s.PO[j1]-s.PO[i2],Px=s.PP[i2]-s.PP[i1],Py=s.PP[j2]-s.PP[j1],Pm=s.PP[j1]-s.PP[i2];
   ll dc=Px*(Oy+Om)-Py*(Ox+Om)+Pm*(Oy-Ox);d-=dc*iB;
   if(d<0){double z=d/T;if(z<-20||ru()>=exp(z))continue;}
   ++feas;int X=i2-i1,Y=j2-j1,MM=j1-i2;
   if(rmin(s.Z,i1,i2)<Y+MM||rmin(s.A,j1,j2)<X+MM)continue;
   if(Y>X&&rmin(s.Z,i2,j1)<Y-X)continue;if(Y<X&&rmin(s.A,i2,j1)<X-Y)continue;
   bool ok=true;for(int q=i1;q<i2&&ok;q++)for(int x:suc[s.p[q]])if(s.pos[x]>=i2&&s.pos[x]<j2){ok=false;break;}
   for(int q=j1;q<j2&&ok;q++)for(int x:pre[s.p[q]])if(s.pos[x]>=i1&&s.pos[x]<j1){ok=false;break;}
   if(!ok)continue;++acc;++xacc;s.G+=six(S);s.E+=six(R);s.C+=dc;
   static uint16_t tmp[MX];int n=0;for(int q=j1;q<j2;q++)tmp[n++]=s.p[q];for(int q=i2;q<j1;q++)tmp[n++]=s.p[q];for(int q=i1;q<i2;q++)tmp[n++]=s.p[q];
   for(int q=i1,z=0;q<j2;q++,z++){int v=s.p[q]=tmp[z];s.pos[v]=q;s.PO[q+1]=s.PO[q]+O[v];s.PP[q+1]=s.PP[q]+I[v];s.A[q]=q-lo_[v];s.Z[q]=hi_[v]-q;}
   cur+=d;if(cur>bF+1e-9){double f=s.F();cur=f;if(f>bF&&s.C<=B){bF=f;best=s;}}
   continue;
  }
  if(typ<14){
   int a=(r&1023)*(N+1)>>10;r>>=10;int pa,b;
   if(a==N){pa=-1;b=rg(N);if(s.pos[b]==0)continue;}
   else{pa=s.pos[a];if(!cnN[a])continue;int z=min((r&65535)*cnN[a]>>16,((r>>16)&65535)*cnN[a]>>16);b=cn[a][z];}
   int pb=s.pos[b];if(pb==pa+1)continue;r=rn();
   if(pb>pa){i=pa+1;j=pb;int m=r&3;
    if(m==0){int x=s.p[i];if(!ciN[x])continue;k=s.pos[ci[x][((r>>8)&65535)*ciN[x]>>16]]+1;if(k<=j)continue;}
    else if(m==1){int x=s.p[j-1];if(!cnN[x])continue;k=s.pos[cn[x][((r>>8)&65535)*cnN[x]>>16]];if(k<=j)continue;}
    else{int L=1<<(1+((r>>2)&3)*(m-1));k=j+1+((r>>24&65535)*L>>16);if(k>N)continue;}
   }else{i=pb;k=pa+1;if(pa==pb)continue;int m=r&7;
    if(m<2){int x=i?s.p[i-1]:N;if(x==N||!cnN[x])continue;j=s.pos[cn[x][((r>>8)&65535)*cnN[x]>>16]];if(j<=i||j>=k)continue;}
    else if(m<4){int x=s.p[k];if(k==N||!ciN[x])continue;j=s.pos[ci[x][((r>>8)&65535)*ciN[x]>>16]]+1;if(j<=i||j>=k)continue;}
    else{int L=1<<(1+((r>>3)&3));int d=1+((r>>24&65535)*L>>16);j=m<6?i+d:k-d;if(j<=i||j>=k)continue;}
   }
  }else{ // local shift of one short block
   i=(r&1023)*N>>10;r>>=10;int x=1+((r&255)*4>>8),y=1+((r>>8&255)*(1<<((r>>16&3)+1))>>8);if(r>>20&1)swap(x,y);j=i+x;k=j+y;if(k>N)continue;}
  ++ev;
  int p0=i?s.p[i-1]:EN,x0=s.p[i],x1=s.p[j-1],y0=s.p[j],y1=s.p[k-1],p1=s.p[k];
  double d=W[p0][y0]+W[y1][x0]+W[x1][p1]-W[p0][x0]-W[x1][y0]-W[y1][p1];
  ll dc=(ll)(s.PP[j]-s.PP[i])*(s.PO[k]-s.PO[j])-(ll)(s.PP[k]-s.PP[j])*(s.PO[j]-s.PO[i]);
  d-=dc*iB;
  if(d<0){double z=d/T;if(z<-20||(ru()>=exp(z)))continue;}
  int X=j-i,Y=k-j;++feas;
  if(rmin(s.Z,i,j)<Y||rmin(s.A,j,k)<X)continue;
  bool ok=true;
  if(X<=Y){for(int q=i;q<j&&ok;q++)for(int x:suc[s.p[q]])if(s.pos[x]<k){ if(s.pos[x]>=j){ok=false;break;}}}
  else for(int q=j;q<k&&ok;q++)for(int x:pre[s.p[q]])if(s.pos[x]>=i&&s.pos[x]<j){ok=false;break;}
  if(ok){ // indirect relations go through members of the two blocks, so direct links suffice
  }else continue;
  ++acc;
  s.G+=S[y1][x0]-(double)S[x1][y0]+(i?S[p0][y0]-(double)S[p0][x0]:0)+(k<N?S[x1][p1]-(double)S[y1][p1]:0);
  s.E+=R[y1][x0]-(double)R[x1][y0]+(i?R[p0][y0]-(double)R[p0][x0]:0)+(k<N?R[x1][p1]-(double)R[y1][p1]:0);s.C+=dc;
  rotate(s.p+i,s.p+j,s.p+k);
  for(int q=i;q<k;q++){int v=s.p[q];s.pos[v]=q;s.PO[q+1]=s.PO[q]+O[v];s.PP[q+1]=s.PP[q]+I[v];s.A[q]=q-lo_[v];s.Z[q]=hi_[v]-q;}
  cur+=d;
  if(cur>bF+1e-9){double f=s.F();cur=f;if(f>bF&&s.C<=B){bF=f;best=s;}}
 }
 for(int i=0;i<N;i++)printf("%d%c",best.p[i]+1,i==N-1?'\n':' ');
 if(getenv("STAT"))fprintf(stderr,"iters %lld ev %lld passed %lld acc %lld xacc %lld F %.6f instr/ev %.0f\n",it,ev,feas,acc,xacc,bF,(TL-t0)*IRATE/ev);
}
