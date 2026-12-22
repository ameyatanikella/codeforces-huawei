#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
#include "guide2.h"
static Guide G;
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
 int R=opt("R",6),st=opt("STEPS",12);double tol=opt("TOL",8),dm=opt("DAMP",.6);double b0=instr();
 G.run(p.data(),iq,opt("BETA",10),R,st,tol,dm);double cost=instr()-b0;
 // ---- beam over prefixes; score = log of the estimated weight of all valid completions
 const int WD=opt("WIDTH",1000);const double be=G.beta,cc=be*INV_B/G.unit,gum=opt("GUM",0);const double occ=opt("OCC",1);const float eps=opt("EPS",1e-4);
 typedef unsigned long long U;struct St{U s[8];double v;ll tok,price;int last,par;};
 vector<vector<float>> lw(N,vector<float>(N));for(int i=0;i<N;i++)for(int j=0;j<N;j++)lw[i][j]=be*((sv(i,j)*(G.unit*.01)-.002*rv(i,j))/G.unit-1);
 vector<double> bj(N);for(int j=0;j<N;j++){double m=1e300;for(int k=lo[j];k<=hi[j];k++)m=min(m,PIN[j]*G.T[k]+O[j]*G.Q[k+1]);bj[j]=m;}
 // y = expected visits from position k on; ly/ln index k means "positions k.. still open"
 vector<vector<float>> ly(N+1,vector<float>(N)),ln=ly;for(int j=0;j<N;j++){double y=0;for(int k=N;k>=0;k--){if(k<N&&k<=hi[j]&&k>=lo[j])y+=G.at(k,j);float q=min(1.f,max(0.f,float(y)));ly[k][j]=occ*log(max(q,eps));ln[k][j]=occ*log(max(1-q,eps));}}
 vector<array<U,8>> pm(N);for(int j=0;j<N;j++){pm[j].fill(0);for(int p:pred_[j])pm[j][p>>6]|=1ull<<(p&63);}
 vector<array<U,8>> hm(N+1);for(int m=0;m<=N;m++){hm[m].fill(0);for(int j=0;j<N;j++)if(hi[j]<=m)hm[m][j>>6]|=1ull<<(j&63);}
 mt19937_64 rg(opt("SEED",1));auto gu=[&]{double u=(rg()>>11)*0x1p-53+1e-300;return -log(-log(u));};
 vector<vector<pair<int,int>>> tr;vector<St> cur(1),nx;St&z=cur[0];memset(&z,0,sizeof z);z.last=-1;z.par=-1;for(int j=0;j<N;j++)z.price+=PIN[j];
 struct Ex{float v;int st,j;double val;};vector<Ex> ex;double c1=instr();ll dead=0,exps=0;
 for(int k=0;k<N;k++){ // choose the agent at position k
  ex.clear();static vector<int> av;av.clear();for(int j=0;j<N;j++)if(lo[j]<=k&&k<=hi[j])av.push_back(j);
  static vector<double> sh;sh.assign(cur.size(),0);
  for(size_t q=0;q<cur.size();q++){double t=0;for(int j:av)t+=cur[q].s[j>>6]>>(j&63)&1?ln[k+1][j]:ly[k+1][j];sh[q]=t;}
  for(size_t q=0;q<cur.size();q++){St&c=cur[q];
   int must=-1,cnt=0;for(int w=0;w<8;w++){U m=hm[k][w]&~c.s[w];cnt+=__builtin_popcountll(m);if(m)must=w*64+__builtin_ctzll(m);}if(cnt>1){dead++;continue;}
   bool bad=false;for(int m=k+1;m<min(N,k+24)&&!bad;m++){int t=0;for(int w=0;w<8;w++)t+=__builtin_popcountll(hm[m][w]&~c.s[w]);bad=t>m-k+1;}if(bad){dead++;continue;}
   for(int j:av){if(c.s[j>>6]>>(j&63)&1)continue;if(must>=0&&j!=must)continue;bool ok=true;for(int w=0;w<8&&ok;w++)ok=!(pm[j][w]&~c.s[w]);if(!ok)continue;
    // exact prefix value: links and the price paid for the tokens read by j; val also carries the price of j's own visit once it is no longer waiting
    double val=c.v+(c.last<0?0:lw[c.last][j])-cc*double(PIN[j])*c.tok+be*G.lam[j]+cc*bj[j];
    double dev=double(c.tok+O[j])-G.T[k+1];
    double v=val+log(G.be[k][G.slot[j]]+1e-30)-cc*dev*double(c.price-PIN[j])+sh[q]-ly[k+1][j]+ln[k+1][j];
    exps++;ex.push_back({float(v+(gum>0?gum*gu():0)),(int)q,j,val});}}
  if(ex.empty()){printf("no states left at %d\n",k);return 0;}
  size_t keep=min(ex.size(),(size_t)WD*2);auto cmp=[](const Ex&a,const Ex&b){return a.v>b.v;};if(keep<ex.size())nth_element(ex.begin(),ex.begin()+keep,ex.end(),cmp),ex.resize(keep);sort(ex.begin(),ex.end(),cmp);
  nx.clear();tr.emplace_back();unordered_set<U> seen;double base=ex[0].val;for(auto&e:ex){if((int)nx.size()>=WD)break;St t=cur[e.st];t.s[e.j>>6]|=1ull<<(e.j&63);U h=e.j*0x9E3779B97F4A7C15ull;for(int w=0;w<8;w++)h=(h^t.s[w])*0xD6E8FEB86659FD93ull,h^=h>>29;if(!seen.insert(h).second)continue;
   t.v=e.val-base;t.tok+=O[e.j];t.price-=PIN[e.j];t.last=e.j;t.par=e.st;tr.back().push_back({e.st,e.j});nx.push_back(t);}
  cur.swap(nx);
 }
 double bestp=-1;vector<int> br;double up=QQ*.001+100.*(N-1);
 for(size_t q=0;q<cur.size();q++){vector<int> r(N);int c=q;for(int k=N-1;k>=0;k--){r[k]=tr[k][c].second;c=tr[k][c].first;}
  double g=0,e=0,t=L0,co=0;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
  double f=(QQ*.001+g)/up*100*exp(-(co+extra)*INV_B-.002*e);if(f>bestp)bestp=f,br=r;}
 fprintf(stderr,"%s width %d: points %.4f  dead %lld expansions %.1fM instr guide %.2e beam %.2e\n",string(v[1]).substr(string(v[1]).rfind('/')+1,12).c_str(),WD,bestp,dead,exps/1e6,cost,instr()-c1);
 for(int x:br)printf("%d ",x+1);puts("");
}
