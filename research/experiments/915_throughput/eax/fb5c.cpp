#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double elapsed(){return instr()/2e10;}
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
#include "guide5.h"
#include "beam5.h"
int main(int c,char**v){
 FILE*f=fopen(v[1],"r");if(fscanf(f,"%d %lld %lld",&N,&L0,&Bud)!=3)return 1;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;int o,p,po;if(fscanf(f,"%lf %d %d %d",&q,&o,&p,&po)!=4)return 1;QQ+=llround(q*1000);extra+=(double)po*o;O[i]=o;PIN[i]=p;}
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
 double b0=instr();static Guide G;static Beam B;B.init();double bt=opt("BETA",15);vector<int> ws;{string s=getenv("WS")?getenv("WS"):"100,1000";stringstream ss(s);string x;while(getline(ss,x,','))ws.push_back(stoi(x));}
 B.occ=opt("OCC",.8);B.wbe=opt("WB",1);B.wlam=opt("WL",1);B.eps=opt("EPS",1e-4);B.resolveEvery=opt("RE",40);B.RQ=opt("RQ",0);B.RR=opt("RR",1);B.RS=opt("RS",5);B.RT=opt("RTOL",3);B.soft=opt("SOFT",1);

 vector<int> r0;double s0=-1;{ifstream uf(getenv("ROUTE"));string ln;getline(uf,ln);istringstream is(ln);int x;while(is>>x)r0.push_back(x-1);}
 auto score=[&](const vector<int>&r){double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}return co>Bud?-1.:(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e);};
 s0=score(r0);const int D=opt("D",30);const double FR=opt("FREE",0);mt19937 rg((int)opt("SEED",1));
 {vector<int> pos(N);for(int k=0;k<N;k++)pos[r0[k]]=k;vector<char> fr(N);for(int j=0;j<N;j++)fr[j]=rg()%1000<FR*1000;
  for(int j=0;j<N;j++)if(!fr[j])lo[j]=max(lo[j],pos[j]-D),hi[j]=min(hi[j],pos[j]+D);p=r0;double g=0;for(int k=1;k<N;k++)g+=sv(r0[k-1],r0[k]);iq=1/(QQ*.001+g);
  // precedence again with the new windows
  vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 vector<int> br;double best=-1;string info;double gi=0;
 G.CLIP=opt("CLIP",50);for(size_t pass=0;pass<ws.size();pass++){
  G.mu=opt("MU",1);if(!pass){G.start(iq);G.curves(p.data());}else{G.curves(B.freeRoute.data());G.k0=-1;fill_n(G.want,N,1.);G.rescale(1/(QQ*.001+B.bestG));}
  G.setBeta(bt);double c0=instr();G.sweep(pass?opt("R2",3):opt("R",6),opt("STEPS",12),opt("TOL",8),opt("DAMP",.6));gi+=instr()-c0;
  B.go(G,ws[pass]);for(int w=ws[pass];B.best<0&&B.freeRoute.empty()&&w<30000;)B.go(G,w*=10);char bf[200];snprintf(bf,200,"[W%d %.4f] ",ws[pass],B.best);info+=bf;if(B.best>best)best=B.best,br=B.route;if(B.freeRoute.empty())break;}
 fprintf(stderr,"input %.4f change %+.4f K %d ",s0,best-s0,G.K);fprintf(stderr,"%s points %.4f %s made %.2fM tried %.2fM dups %.2fM evals %d instr total %.2e\n",string(v[1]).substr(string(v[1]).rfind('/')+1,12).c_str(),best,info.c_str(),B.made/1e6,B.tried/1e6,B.dups/1e6,G.evals,instr()-b0);
 for(int x:br)printf("%d ",x+1);puts("");
}
