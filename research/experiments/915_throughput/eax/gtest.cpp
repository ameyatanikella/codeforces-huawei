#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
#include "guide.h"
static Guide G;
int main(int c,char**v){
 FILE*f=fopen(v[1],"r");if(fscanf(f,"%d %lld %lld",&N,&L0,&Bud)!=3)return 1;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;int o,p,po;if(fscanf(f,"%lf %d %d %d",&q,&o,&p,&po)!=4)return 1;QQ+=llround(q*1000);O[i]=o;PIN[i]=p;}
 S_.assign(N,vector<int>(N));R_=S_;for(auto*m:{&S_,&R_})for(auto&r:*m)for(int&x:r){double d;if(fscanf(f,"%lf",&d)!=1)return 1;x=lround(d*1000);}
 int M;if(fscanf(f,"%d",&M)!=1)return 1;for(int i=0;i<M;i++){int a,b;if(fscanf(f,"%d %d",&a,&b)!=2)return 1;succ[a-1].push_back(b-1);pred_[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 1;lo[i]--;hi[i]--;}
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 ifstream pf(v[2]);string line;vector<vector<int>> P;while(getline(pf,line)){istringstream is(line);vector<int> r;int x;while(is>>x)r.push_back(x-1);if((int)r.size()==N)P.push_back(r);}
 // start from a plain order by window centre: no knowledge of a good route
 vector<int> p(N);iota(p.begin(),p.end(),0);stable_sort(p.begin(),p.end(),[&](int a,int b){return lo[a]+hi[a]<lo[b]+hi[b];});
 double g0=0;for(auto&r:P)for(int k=1;k<N;k++)g0+=sv(r[k-1],r[k])/P.size();double iq=1/(QQ*.001+(opt("KNOWG",0)?g0:88.*(N-1)));
 double b0=instr();G.beta=opt("BETA",10);G.start(iq);G.curves(p.data());G.weights();double b1=opt("BETA0",G.beta);
 int R=opt("R",6),st=opt("STEPS",12);double tol=opt("TOL",8),dm=opt("DAMP",.6);
 for(int r=0;r<=R;r++){double bb=min(G.beta,1e9);(void)bb;if(b1<opt("BETA",10)){G.beta=min(opt("BETA",10),b1*pow(opt("BETA",10)/b1,r/max(1.,R*.5)));G.weights();}else G.beta=opt("BETA",10);
  G.nodes();double err=G.solve(st,tol),ch=0;if(r<R)ch=G.messages(dm),G.meanCurves(.8);
  G.finish();double mr=0,t5=0,t8=0,t1=0,pm=0,ll_=0;int n=0;for(auto&q:P)for(int k=1;k<N;k++){int i=q[k-1],j=q[k],a=1;for(int x=0;x<N;x++)a+=G.odds[i][x]>G.odds[i][j];mr+=min(a,60);t1+=a==1;t5+=a<=5;t8+=a<=8;pm+=G.odds[i][j];ll_+=log(G.odds[i][j]+1e-9);n++;}
  printf("%s round %d: beta %.1f evals %d err %.1f change %.1f | mean rank %.2f top1 %.1f%% top5 %.1f%% top8 %.1f%% mean odds %.3f mean log %.3f | instr %.2e\n",string(v[1]).substr(string(v[1]).rfind('/')+1,12).c_str(),r,G.beta,G.evals,err,ch,mr/n,100*t1/n,100*t5/n,100*t8/n,pm/n,ll_/n,instr()-b0);}
}
