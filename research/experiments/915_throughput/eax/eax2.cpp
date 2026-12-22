// Prototype: many quick anneals, then edge-assembly crossover for a directed route with an ordering cost.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;typedef unsigned long long ull;
const int X=512;
static int N,D;static ll L0,BB,QQ,base_;
static int O[X],PI_[X];static int S[X][X],R[X][X],Lw[X],Rw[X];static vector<int> bef[X],aft[X];
static double W[X][X];static int SC[X][32],PC[X][32];static double invB;static int KC=16;
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
struct Rng{ull s;ull next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}int below(int n){return (unsigned)(((next()>>32)*(ull)n)>>32);}double u(){return (next()>>11)*0x1p-53;}} rng;
static double now(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
struct Route{int s[X],p[X];double F;ll G,E,C;bool ok;};
static double value(ll G,ll E,ll C){return log((QQ+G)*.001)-C*invB-2e-6*E;}
// full evaluation of a successor list
static bool eval(Route&r,bool force=false){
 int pos[X];ll G=0,E=0,C=base_,t=0;int k=0;bool ok=true;
 for(int x=r.s[D];x!=D;x=r.s[x]){pos[x]=++k;C+=t*PI_[x];t+=O[x];if(k<Lw[x]||k>Rw[x])ok=false;int y=r.s[x];if(y!=D)G+=S[x][y],E+=R[x][y];if(k>N)break;}
 r.G=G;r.E=E;r.C=C;r.F=value(G,E,C);if(C>BB)ok=false;
 if(k!=N){r.ok=false;return false;}
 if(ok)for(int x=0;x<N&&ok;x++)for(int y:aft[x])if(pos[x]>pos[y]){ok=false;break;}
 return r.ok=ok;
}
static double best=-1e9;static Route bestR;
static void lists(double q){
 for(int i=0;i<=N;i++)for(int j=0;j<=N;j++)W[i][j]=(i<N&&j<N&&i!=j)?S[i][j]*.001*q-2e-6*R[i][j]:0;
 // ordering cost of putting j right after i, seen from their natural places (Smith ratio): small correction only
 vector<pair<double,int>> v;
 for(int i=0;i<N;i++){
  v.clear();for(int j=0;j<N;j++)if(j!=i&&find(bef[i].begin(),bef[i].end(),j)==bef[i].end()&&Lw[i]+1<=Rw[j])v.push_back({-W[i][j],j});
  int k=min<int>(KC,v.size());partial_sort(v.begin(),v.begin()+k,v.end());for(int t=0;t<KC;t++)SC[i][t]=t<k?v[t].second:v[0].second;
  v.clear();for(int j=0;j<N;j++)if(j!=i&&find(aft[i].begin(),aft[i].end(),j)==aft[i].end()&&Lw[j]+1<=Rw[i])v.push_back({-W[j][i],j});
  k=min<int>(KC,v.size());partial_sort(v.begin(),v.begin()+k,v.end());for(int t=0;t<KC;t++)PC[i][t]=t<k?v[t].second:v[0].second;
 }
}
// quick anneal by exchanging neighbouring blocks
struct Fast{
 int a[X],pos[X];ll PO[X],PP[X];ll G,E,C;
 void load(const vector<int>&v){for(int i=0;i<N;i++)a[i]=v[i];rebuild(0,N);G=E=0;C=base_;for(int i=0;i<N;i++){C+=PO[i]*PI_[a[i]];if(i+1<N)G+=S[a[i]][a[i+1]],E+=R[a[i]][a[i+1]];}}
 void rebuild(int l,int r){if(!l)PO[0]=PP[0]=0;for(int i=l;i<r;i++){pos[a[i]]=i;PO[i+1]=PO[i]+O[a[i]];PP[i+1]=PP[i]+PI_[a[i]];}}
 int at(int i)const{return i<0||i>=N?D:a[i];}
 double run(ll it,double T0,double T1){
  double q=1/((QQ+G)*.001);double T=T0,mul=pow(T1/T0,1./max<ll>(1,it/256));ll acc=0;
  for(ll z=0;z<it;z++){
   if(!(z&255)){T*=mul;q=1/((QQ+G)*.001);}
   int x=rng.below(N),y;unsigned h=rng.next()&1023;int t=min(KC-1,int((h*h>>10)*KC>>10));
   if(rng.next()&1)y=SC[x][t];else{y=x;x=PC[y][t];}
   int i=pos[x]+1,j=pos[y];if(i==j)continue;int A,b,c;
   ull rr=rng.next();int len=1+((rr&3)?int((rr>>8)%3):int((rr>>8)%50));
   if(i<j){if(rr>>7&1){A=i;b=j;c=min(N,j+len);}else{A=max(0,i-len);b=i;c=j;}}
   else{if(i-j<2)continue;A=j;c=i;b=rr>>7&1?min(i-1,j+len):max(j+1,i-len);}
   int u=at(A-1),v=a[A],w=a[b-1],p=a[b],o=a[c-1],n=at(c);
   int dG=S[u][p]+S[o][v]+S[w][n]-S[u][v]-S[w][p]-S[o][n],dE=R[u][p]+R[o][v]+R[w][n]-R[u][v]-R[w][p]-R[o][n];
   ll dC=(PO[c]-PO[b])*(PP[b]-PP[A])-(PO[b]-PO[A])*(PP[c]-PP[b]);
   double d=dG*.001*q-2e-6*dE-dC*invB;
   if(d<0&&d<T*log(rng.u()+1e-300))continue;
   if(C+dC>BB&&dC>0)continue;
   int lx=b-A,ly=c-b;bool ok=true;
   for(int k=A;k<b;k++)ok&=k+1+ly<=Rw[a[k]];
   for(int k=b;k<c;k++)ok&=k+1-lx>=Lw[a[k]];
   if(!ok)continue;
   if(lx<=ly){for(int k=A;k<b&&ok;k++)for(int s:aft[a[k]])if(pos[s]>=b&&pos[s]<c){ok=false;break;}}
   else for(int k=b;k<c&&ok;k++)for(int s:bef[a[k]])if(pos[s]>=A&&pos[s]<b){ok=false;break;}
   if(!ok)continue;
   rotate(a+A,a+b,a+c);rebuild(A,c);G+=dG;E+=dE;C+=dC;acc++;
  }
  return value(G,E,C);
 }
 void save(Route&r){int p=D;for(int i=0;i<N;i++){r.s[p]=a[i];r.p[a[i]]=p;p=a[i];}r.s[p]=D;r.p[D]=p;eval(r);}
};
static Fast fs;
static vector<int> feasible(){
 vector<int> L(Lw,Lw+N),Rr(Rw,Rw+N),deg(N),o;for(int x=0;x<N;x++)deg[x]=bef[x].size();
 for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
 for(size_t i=0;i<o.size();i++)for(int y:aft[o[i]]){L[y]=max(L[y],L[o[i]]+1);if(!--deg[y])o.push_back(y);}
 for(int i=N-1;i>=0;i--)for(int y:aft[o[i]])Rr[o[i]]=min(Rr[o[i]],Rr[y]-1);
 for(int x=0;x<N;x++)deg[x]=bef[x].size();vector<char> used(N);vector<int> r;
 for(int k=1;k<=N;k++){int b=-1;for(int x=0;x<N;x++)if(!used[x]&&!deg[x]&&L[x]<=k&&(b<0||Rr[x]<Rr[b]))b=x;if(b<0){fprintf(stderr,"no start\n");exit(1);}used[b]=1;r.push_back(b);for(int y:aft[b])deg[y]--;}
 return r;
}
static vector<Route> pop;static int Fq[X][X];
static ll kids,feas,cycs,gens;static ll why[4],better[4],subs;
static double entropyLoss(const Route&A,const Route&c,int P){
 double h=0;auto f=[&](int n){return n>0?-(double)n/P*log((double)n/P):0.;};
 for(int x=0;x<=N;x++)if(A.s[x]!=c.s[x]){int n=Fq[x][A.s[x]];h+=f(n-1)-f(n);n=Fq[x][c.s[x]];h+=f(n+1)-f(n);}
 return h;
}
static bool child(const Route&A,const Route&B,const vector<int>&cy,Route&c,const int*posA,const ll*TA,const ll*VA){
 memcpy(c.s,A.s,sizeof c.s);memcpy(c.p,A.p,sizeof c.p);
 for(int x:cy){int y=B.s[x];c.s[x]=y;c.p[y]=x;}
 static int lab[X];static int cnt[X],start[X];int m=0,tot=0;
 for(int i=0;i<=N;i++)lab[i]=-1;
 auto walk=[&](int st){int n=0,x=st;do{lab[x]=m;n++;x=c.s[x];}while(x!=st);cnt[m]=n;start[m]=st;m++;tot+=n;};
 walk(D);if(tot<=N)for(int x:cy)if(lab[x]<0){walk(x);if(tot==N+1)break;}
 int left=m-1;
 while(left>0){
  int u=-1;for(int i=1;i<m;i++)if(cnt[i]>0&&(u<0||cnt[i]<cnt[u]))u=i;
  ll OU=0,PU=0;{int x=start[u];do{OU+=O[x];PU+=PI_[x];x=c.s[x];}while(x!=start[u]);}
  double bg=-1e18;int ba=-1,bb=-1;
  auto slot=[&](int b){int k=b==D?0:posA[b]+1;return -(PU*(double)TA[k]-OU*(double)VA[k])*invB;};
  int a=start[u];
  do{
   int a1=c.s[a];double rem=W[a][a1];
   for(int t=0;t<10;t++){
    int y=SC[a][t];if(lab[y]!=u){int b=c.p[y];double g=W[a][y]+W[b][a1]-rem-W[b][y]+slot(b);if(g>bg)bg=g,ba=a,bb=b;}
    int b=PC[a1][t];if(lab[b]!=u){int y=c.s[b];double g=W[a][y]+W[b][a1]-rem-W[b][y]+slot(b);if(g>bg)bg=g,ba=a,bb=b;}
   }
   a=a1;
  }while(a!=start[u]);
  if(ba<0)return false;
  int a1=c.s[ba],b1=c.s[bb],to=lab[bb];
  c.s[ba]=b1;c.p[b1]=ba;c.s[bb]=a1;c.p[a1]=bb;
  int x=a1;for(int k=0;k<cnt[u];k++){lab[x]=to;x=c.s[x];}
  cnt[to]+=cnt[u];cnt[u]=0;left--;
 }
 subs+=m-1;
 {int pos[X],k=0;bool w=0,p=0;ll t=0,C=base_;for(int x=c.s[D];x!=D;x=c.s[x]){pos[x]=++k;C+=t*PI_[x];t+=O[x];if(k<Lw[x]||k>Rw[x])w=1;}for(int x=0;x<N;x++)for(int y:aft[x])if(pos[x]>pos[y])p=1;
  eval(c);int z=C>BB?3:w&&p?2:w?1:p?0:-1;if(z>=0){why[z]++;if(c.F>A.F)better[z]++;}}
 return eval(c);
}
int main(){
 double t0=now();
 if(scanf("%d %lld %lld",&N,&L0,&BB)!=3)return 1;D=N;invB=1./BB;
 for(int i=0;i<N;i++){double q;int o,p,po;scanf("%lf %d %d %d",&q,&o,&p,&po);QQ+=llround(q*1000);O[i]=o;PI_[i]=p;base_+=(ll)p*L0+(ll)po*o;}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);S[i][j]=lround(v*1000);}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);R[i][j]=lround(v*1000);}
 int M;scanf("%d",&M);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);aft[a-1].push_back(b-1);bef[b-1].push_back(a-1);}
 for(int i=0;i<N;i++)scanf("%d %d",Lw+i,Rw+i);
 rng.s=opt("SEED",1)*7919+88172645463325252ull;for(int i=0;i<20;i++)rng.next();
 int P=opt("POP",64),NCH=opt("NCH",30),GEN=opt("GEN",200);ll IT=opt("IT",60000);double T0=opt("T0",.35),T1=opt("T1",.03);
 double upper=QQ*.001+100.*(N-1);auto pts=[&](double F){return 100*exp(F)/upper;};
 vector<int> st=feasible();fs.load(st);
 // one short warm-up run gives the scale of G for the link values
 double q=1/((QQ+90000.*(N-1))*.001);lists(q);double link=100*q;
 double r0=now();
 double sum=0;
 {ifstream f(getenv("POPFILE"));string line;while(getline(f,line)&&(int)pop.size()<P){istringstream z(line);vector<int> v;int x;while(z>>x)v.push_back(x-1);if((int)v.size()!=N)continue;fs.load(v);Route r;fs.save(r);pop.push_back(r);}}
 P=pop.size();for(auto&r:pop){sum+=pts(r.F);if(r.ok&&r.F>best)best=r.F,bestR=r;}
 {double dl=0,nc=0,mx=0;int np=0;map<int,int> hs;for(int i=0;i<P;i++)for(int j=0;j<P;j++)if(i!=j){int d=0;vector<char> v(N+1);for(int x=0;x<=N;x++)if(!v[x]){if(pop[i].s[x]==pop[j].s[x])continue;int z=x,l=0;do{v[z]=1;l++;z=pop[j].p[pop[i].s[z]];}while(z!=x);d+=l;nc++;mx+=l*l;hs[min(l,40)]++;}dl+=d;np++;}
  fprintf(stderr,"pairs differ in %.0f links, %.1f cycles; sizes:",dl/np,nc/np);for(auto&[k,c]:hs)if(k<=8||k==40)fprintf(stderr," %d:%.1f",k,double(c)/np);fputs("\n",stderr);}
 double r1=now();fprintf(stderr,"read %.2fs, %d anneals %.2fs: mean %.4f best %.4f\n",r0-t0,P,r1-r0,sum/P,pts(best));
 for(auto&r:pop)for(int x=0;x<=N;x++)Fq[x][r.s[x]]++;
 vector<int> ord(P);iota(ord.begin(),ord.end(),0);int stale=0;double last=best;bool ent=opt("ENT",1);
 for(int g=0;g<GEN;g++){
  gens++;for(int i=P-1;i>0;i--)swap(ord[i],ord[rng.below(i+1)]);
  int moved=0;
  for(int i=0;i<P;i++){
   Route&A=pop[ord[i]];const Route&B=pop[ord[(i+1)%P]];
   static int posA[X];static ll TA[X],VA[X];{int k=0;ll t=0,v=0;for(int x=A.s[D];x!=D;x=A.s[x]){posA[x]=k++;t+=O[x];v+=PI_[x];TA[k]=t;VA[k]=v;}TA[0]=VA[0]=0;}
   static bool vis[X];memset(vis,0,sizeof vis);vector<vector<int>> cy;
   for(int x=0;x<=N;x++)if(!vis[x]){if(B.s[x]==A.s[x]){vis[x]=1;continue;}cy.emplace_back();int z=x;do{vis[z]=1;cy.back().push_back(z);z=B.p[A.s[z]];}while(z!=x);}
   if(cy.empty())continue;cycs+=cy.size();
   for(int k=cy.size()-1;k>0;k--)swap(cy[k],cy[rng.below(k+1)]);
   double be=0;Route keep;bool got=false;
   for(int k=0;k<(int)cy.size()&&k<NCH;k++){
    Route c;kids++;if(!child(A,B,cy[k],c,posA,TA,VA))continue;feas++;
    double d=c.F-A.F;if(d<=1e-12)continue;
    double e=d;if(ent){double h=entropyLoss(A,c,P);e=h>=0?d*1e6:d/-h;}
    if(e>be)be=e,keep=c,got=true;
   }
   if(got){moved++;for(int x=0;x<=N;x++)if(A.s[x]!=keep.s[x])Fq[x][A.s[x]]--,Fq[x][keep.s[x]]++;A=keep;if(A.F>best)best=A.F,bestR=A;}
  }
  double mean=0;for(auto&r:pop)mean+=pts(r.F);mean/=P;
  if(getenv("VERB")&&(g<5||g%10==0))fprintf(stderr,"gen %d mean %.4f best %.4f moved %d  %.2fs\n",g,mean,pts(best),moved,now()-r1);
  if(best>last+1e-12)last=best,stale=0;else if(++stale>25||!moved)break;
 }
 double r2=now();fprintf(stderr,"crossover %.2fs: %lld gens %lld kids %.0f%% feasible, best %.4f\n   blocked by precedence %.0f%% window %.0f%% both %.0f%% cost %.0f%%; of these better %.1f%% %.1f%% %.1f%% %.1f%%; cycles per pair %.1f, subtours per child %.2f\n",r2-r1,gens,kids,100.*feas/max(1ll,kids),pts(best),100.*why[0]/kids,100.*why[1]/kids,100.*why[2]/kids,100.*why[3]/kids,100.*better[0]/kids,100.*better[1]/kids,100.*better[2]/kids,100.*better[3]/kids,double(cycs)/(gens*P),double(subs)/kids);
 for(int x=bestR.s[D];x!=D;x=bestR.s[x])printf("%d ",x+1);puts("");
}
