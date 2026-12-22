#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double elapsed(){return instr()/2e10;}
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
#include "guide5b.h"
int main(int c,char**v){
 FILE*f=fopen(v[1],"r");if(fscanf(f,"%d %lld %lld",&N,&L0,&Bud)!=3)return 1;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;int o,p,po;if(fscanf(f,"%lf %d %d %d",&q,&o,&p,&po)!=4)return 1;QQ+=llround(q*1000);extra+=(double)po*o;O[i]=o;PIN[i]=p;}
 S_.assign(N,vector<int>(N));R_=S_;for(auto*m:{&S_,&R_})for(auto&r:*m)for(int&x:r){double d;if(fscanf(f,"%lf",&d)!=1)return 1;x=lround(d*1000);}
 int M;if(fscanf(f,"%d",&M)!=1)return 1;for(int i=0;i<M;i++){int a,b;if(fscanf(f,"%d %d",&a,&b)!=2)return 1;succ[a-1].push_back(b-1);pred_[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 1;lo[i]--;hi[i]--;}
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 static Guide G;G.CLIP=78;
 vector<int> r;{ifstream pf(v[2]);string t((istreambuf_iterator<char>(pf)),{});stringstream is(t);int x;while(is>>x)r.push_back(x-1);if((int)r.size()>N)r.erase(r.begin(),r.end()-N);}
 double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
 double sc=(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e),unit=100/(QQ*.001+g);
 G.start(1/(QQ*.001+g));G.curves(r.data()); // smooth solution first
 G.SHIFT=0;G.CLIP=50;G.setBeta(20);double err=0;for(int i=0;i<12;i++){G.nodes();err=G.solve(12,.5);if(err<.5&&i>1)break;}
 const double u=INV_B/unit;auto node=[&](int j,int k){return -u*(PIN[j]*G.T[k]+O[j]*G.Q[k+1]);};
 vector<vector<float>> L(N,vector<float>(N));for(int i=0;i<N;i++)for(int j=0;j<N;j++)L[i][j]=i==j?-1e9:.01*sv(i,j)-.002/unit*rv(i,j);
 for(int i=0;i<N;i++)for(int j:succ[i])L[j][i]=-1e9;
 double val=0;for(int k=0;k<N;k++){val+=node(r[k],k);if(k)val+=L[r[k-1]][r[k]];}
 vector<double> lam(N),bl;for(int j=0;j<N;j++)lam[j]=G.lam[j]+G.cen[j];
 vector<vector<int>> op(N);for(int k=0;k<N;k++)for(int j=0;j<N;j++)if(lo[j]<=k&&hi[j]>=k)op[k].push_back(j);
 vector<vector<short>> from(N,vector<short>(N));vector<double> cur(N),nx(N);double best=1e18,first=0;int IT=opt("IT",400);vector<double> vel(N,0.);double theta=1;int bad=0;
 bl=lam;for(int it=0;it<IT;it++){
  static vector<vector<short>> f2(N,vector<short>(N));static vector<double> c2(N),n2(N);const bool nb=opt("NB",0);
  for(int j:op[0])cur[j]=node(j,0)+lam[j],c2[j]=-1e18,from[0][j]=f2[0][j]=-1;
  for(int k=1;k<N;k++){int n=op[k-1].size();for(int j:op[k]){double b=-1e18,b2=-1e18;int w=-1,w2=-1;for(int q=0;q<n;q++){int i=op[k-1][q];double x=(nb&&k>1&&from[k-1][i]==j?c2[i]:cur[i])+L[i][j];if(x>b)b2=b,w2=w,b=x,w=i;else if(x>b2)b2=x,w2=i;}double nd=node(j,k)+lam[j];nx[j]=b+nd;n2[j]=b2+nd;from[k][j]=w;f2[k][j]=w2;}swap(cur,nx);swap(c2,n2);}
  double z=-1e18;int e=-1;for(int j:op[N-1])if(cur[j]>z)z=cur[j],e=j;
  vector<int> vis(N,0);for(int k=N-1,j=e,ban=-1;k>=0;k--){vis[j]++;if(!k)break;int p=from[k][j];if(nb&&p==ban)p=f2[k][j];ban=-1;
   // the chosen predecessor p of j may itself not come from j
   ban=j;j=p;}
  double sl=0;for(int j=0;j<N;j++)sl+=lam[j];z-=sl;if(!it)first=z;
  if(z<best-1e-6)best=z,bl=lam,bad=0;else if(++bad>=15)theta*=.6,bad=0,lam=bl;
  double nn=0;for(int j=0;j<N;j++){vel[j]=.7*vel[j]+.3*(vis[j]-1);nn+=vel[j]*vel[j];}if(nn<1e-12)break;
  double step=theta*max(.05,z-val)*.5/nn;for(int j=0;j<N;j++)lam[j]-=step*vel[j];
 }
 double miss=0;for(int k=1;k<N;k++)miss+=1-L[r[k-1]][r[k]];
 printf("%s score %.3f cost/B %.3f | link units above this route: smooth prices %.2f, improved %.2f | limit +%.3f points | missing per link %.3f K %d\n",string(v[1]).substr(string(v[1]).rfind('/')+1).c_str(),sc,co*INV_B,first-val,best-val,sc*(exp((best-val)*unit)-1),miss/(N-1),G.K);
}
