#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
#include "guide3.h"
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
 double b0=instr();static Guide G;double bt=opt("BETA",15);const int PS=opt("PASS",2),W1=opt("W1",100);
 vector<int> route;double lastG=0;double cost=0,bestAll=-1;vector<int> brAll;string info;ll expsAll=0;
 for(int pass=0;pass<PS;pass++){const bool final_=pass==PS-1;
 G.mu=opt("MU",1);if(!pass){G.start(iq);G.curves(p.data());}else{G.curves(route.data());G.k0=-1;fill_n(G.want,N,1.);G.rescale(1/(QQ*.001+lastG));}
 const double bon=pass>=opt("BF",2)?opt("BON",.1):0;const int inc=pass&&opt("KEEP",1)?1:0;
 G.setBeta(bt);if(bon>0)G.bonus(brAll,bon);G.sweep(pass?opt("R2",3):opt("R",6),opt("STEPS",12),opt("TOL",8),opt("DAMP",.6));
 cost=instr()-b0;
 const int WD=final_?opt("WIDTH",1000):W1,RE=opt("RE",40),RR=opt("RR",1),RS=opt("RS",5);const double RT=opt("RTOL",3),SOFT=opt("SOFT",1);const double occ=opt("OCC",1);const float eps=opt("EPS",1e-4);
 typedef unsigned long long U;struct St{U s[8];double v;ll tok,price;int last,par;};
 vector<vector<float>> lw(N,vector<float>(N));for(int i=0;i<N;i++)for(int j=0;j<N;j++)lw[i][j]=bt*((sv(i,j)*(G.unit*.01)-.002*rv(i,j))/G.unit-1);const double cc=bt*INV_B/G.unit*G.mu;if(bon>0)for(int k=1;k<N;k++)lw[brAll[k-1]][brAll[k]]+=bt*bon;U is_[8]={};int il=-1,ic=inc?0:-1;
 // y = expected visits from position k on; ly/ln index k means "positions k.. still open"
 vector<vector<float>> ly(N+1,vector<float>(N)),ln=ly;auto occupancy=[&](int from){for(int j=0;j<N;j++){double y=0;for(int k=N;k>=from;k--){if(k<N&&k<=hi[j]&&k>=lo[j])y+=G.at(k,j);float q=min(1.f,max(0.f,float(y)));ly[k][j]=occ*log(max(q,eps));ln[k][j]=occ*log(max(1-q,eps));}}};occupancy(0);
 vector<array<U,8>> pm(N);for(int j=0;j<N;j++){pm[j].fill(0);for(int p:pred_[j])pm[j][p>>6]|=1ull<<(p&63);}
 vector<array<U,8>> hm(N+1);for(int m=0;m<=N;m++){hm[m].fill(0);for(int j=0;j<N;j++)if(hi[j]<=m)hm[m][j>>6]|=1ull<<(j&63);}
 vector<vector<pair<int,int>>> tr;vector<St> cur(1),nx;St&z=cur[0];memset(&z,0,sizeof z);z.last=-1;z.par=-1;for(int j=0;j<N;j++)z.price+=PIN[j];
 struct Ex{float v;int st,j;double val;};vector<Ex> ex;double c1=instr();ll dead=0,exps=0;int minw=1<<30;
 for(int k=0;k<N;k++){
  ex.clear();static vector<int> av;av.clear();for(int j=0;j<N;j++)if(lo[j]<=k&&k<=hi[j])av.push_back(j);
  static vector<double> wt;wt.assign(N,0);for(int j:av)wt[j]=ly[k+1][j]-bt*(G.lam[j]+G.cen[j]);
  for(size_t q=0;q<cur.size();q++){St&c=cur[q];
   int must=-1,cnt=0;for(int w=0;w<8;w++){U m=hm[k][w]&~c.s[w];cnt+=__builtin_popcountll(m);if(m)must=w*64+__builtin_ctzll(m);}if(cnt>1){dead++;continue;}
   bool bad=false;for(int m=k+1;m<min(N,k+24)&&!bad;m++){int t=0;for(int w=0;w<8;w++)t+=__builtin_popcountll(hm[m][w]&~c.s[w]);bad=t>m-k+1;}if(bad){dead++;continue;}
   double sh=0;for(int j:av)sh+=c.s[j>>6]>>(j&63)&1?ln[k+1][j]:wt[j];
   for(int j:av){if(c.s[j>>6]>>(j&63)&1)continue;if(must>=0&&j!=must)continue;bool ok=true;for(int w=0;w<8&&ok;w++)ok=!(pm[j][w]&~c.s[w]);if(!ok)continue;
    double val=c.v+(c.last<0?0:lw[c.last][j])-cc*double(PIN[j])*c.tok,dev=double(c.tok+O[j])-G.T[k+1];
    double v=val+log(G.be[k][G.slot[j]]+1e-30)-cc*dev*double(c.price-PIN[j])+sh-wt[j]+ln[k+1][j];
    exps++;ex.push_back({float(v),(int)q,j,val});}}
  if(ex.empty()){fprintf(stderr,"no states left at %d\n",k);break;}
  size_t keep=min(ex.size(),(size_t)WD*2);auto cmp=[](const Ex&a,const Ex&b){return a.v>b.v;};if(keep<ex.size())nth_element(ex.begin(),ex.begin()+keep,ex.end(),cmp),ex.resize(keep);sort(ex.begin(),ex.end(),cmp);
  nx.clear();tr.emplace_back();unordered_set<U> seen;double base=ex[0].val;static vector<float> sc;sc.clear();for(auto&e:ex){if((int)nx.size()>=WD)break;St t=cur[e.st];t.s[e.j>>6]|=1ull<<(e.j&63);U h=e.j*0x9E3779B97F4A7C15ull;for(int w=0;w<8;w++)h=(h^t.s[w])*0xD6E8FEB86659FD93ull,h^=h>>29;if(!seen.insert(h).second)continue;
   t.v=e.val-base;t.tok+=O[e.j];t.price-=PIN[e.j];t.last=e.j;t.par=e.st;tr.back().push_back({e.st,e.j});nx.push_back(t);sc.push_back(e.v);}
  if(ic>=0){ // the best route so far always stays
   int j=brAll[k],np=-1;is_[j>>6]|=1ull<<(j&63);for(size_t q=0;q<nx.size();q++)if(nx[q].last==j&&!memcmp(nx[q].s,is_,64)){np=q;break;}
   if(np<0){const St&c=cur[ic];St t=c;t.s[j>>6]|=1ull<<(j&63);t.v=c.v+(c.last<0?0:lw[c.last][j])-cc*double(PIN[j])*c.tok-base;t.tok+=O[j];t.price-=PIN[j];t.last=j;t.par=ic;tr.back().push_back({ic,j});nx.push_back(t);sc.push_back(sc.back());np=nx.size()-1;}
   ic=np;}
  cur.swap(nx);if(k>30)minw=min(minw,(int)cur.size());
  if(RE&&k+1<N&&(k+1)%RE==0&&k+2<N){ // re-solve the rest of the route for the present beam
   double tot=0;static vector<double> wq;wq.assign(cur.size(),0);for(size_t q=0;q<cur.size();q++)tot+=wq[q]=exp(SOFT*(sc[q]-sc[0]));
   fill_n(G.want,N,1.);memset(G.start_,0,sizeof G.start_);for(int j=0;j<N;j++)if(hi[j]<=k)G.want[j]=0;G.t0=0;double pq=0;
   for(size_t q=0;q<cur.size();q++){double w=wq[q]/tot;G.start_[G.slot[cur[q].last]]+=w;G.t0+=w*cur[q].tok;pq+=w*cur[q].price;for(int j:av)if(hi[j]>k&&(cur[q].s[j>>6]>>(j&63)&1))G.want[j]-=w;}
   G.k0=k;G.nh=0;double dt=G.t0-G.T[k+1];for(int m=k+1;m<=N;m++)G.T[m]+=dt*double(N-m)/(N-k-1.);(void)pq;
   G.sweep(RR,RS,RT,opt("DAMP",.6));occupancy(k+1);
  }
 }
 double bestp=-1,cb=0,free_=-1,cf=0,bg=0;vector<int> br,fr;double up=QQ*.001+100.*(N-1);
 for(size_t q=0;q<cur.size();q++){vector<int> r(N);int c=q;for(int k=N-1;k>=0;k--){r[k]=tr[k][c].second;c=tr[k][c].first;}
  double g=0,e=0,t=L0,co=0;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
  double f=(QQ*.001+g)/up*100*exp(-(co+extra)*INV_B-.002*e);if(f>free_)free_=f,cf=(co+extra)*INV_B,fr=r,bg=g;if(co+extra<=Bud&&f>bestp)bestp=f,br=r,cb=(co+extra)*INV_B;}
 route=fr;lastG=bg;expsAll+=exps;char bf[200];snprintf(bf,200,"[W%d %.4f C/B %.3f G/N %.1f dead %lld nar %d] ",WD,bestp,cb,bg/N,dead,minw);if(PS<4||pass==1||(pass+1)%5==0)info+=bf;if(bestp>bestAll)bestAll=bestp,brAll=br;}
 fprintf(stderr,"%s points %.4f %s expansions %.1fM evals %d instr total %.2e\n",string(v[1]).substr(string(v[1]).rfind('/')+1,12).c_str(),bestAll,info.c_str(),expsAll/1e6,G.evals,instr()-b0);
 for(int x:brAll)printf("%d ",x+1);puts("");
}
