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
 G.start(1/(QQ*.001+g));G.curves(r.data());string out;double bg=1e9;stringstream bs(getenv("BL")?getenv("BL"):"20,40,80,160,320");string bx;
 while(getline(bs,bx,',')){double b=stod(bx);G.SHIFT=min(40.,b*.5);G.CLIP=opt("CLIP",50);G.setBeta(b);double err=0;int R=opt("R",12);for(int i=0;i<R;i++){G.nodes();err=G.solve(opt("STEPS",12),opt("TOL",.5));if(err<opt("TOL",.5)&&i>1)break;}
  double cap=0;{const float lim=exp(-G.CLIP)*1.02f;for(int k=0;k<N;k++)for(int j=0;j<N;j++)if(lo[j]<=k&&hi[j]>=k&&G.base[k*G.KS+G.slot[j]]<=lim)cap+=G.at(k,j);}
  double gr[505],z=G.eval(G.lam,gr);
  double val=0;const double u=INV_B/unit;for(int k=0;k<N;k++){int j=r[k];val+=G.cen[j]-u*(PIN[j]*G.T[k]+O[j]*G.Q[k+1]);if(k)val+=.01*sv(r[k-1],j)-.002/unit*rv(r[k-1],j)-1+G.SHIFT/b;}
  double gap=z-val;bg=min(bg,gap);char bf[199];snprintf(bf,199," b%g:%.2f(err%.1f cap%.1f)",b,gap,err,cap);out+=bf;}
 printf("%s score %.3f cost/B %.3f | gap in link units%s | limit +%.3f points, evals %d K %d\n",string(v[1]).substr(string(v[1]).rfind('/')+1).c_str(),sc,co*INV_B,out.c_str(),sc*(exp(bg*unit)-1),G.evals,G.K);
}
