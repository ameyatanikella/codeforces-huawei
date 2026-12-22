// Assignment-neighbourhood descent on a finished route.
// lap INSTANCE ROUTE SECONDS SEED : remove many non-adjacent pieces of equal length, reinsert them optimally.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
#include <map>
#include <random>
using namespace std;using ll=long long;
int N;ll L0,B;vector<double>S,R;vector<ll>O,PI,PO;double Qs=0;vector<vector<int>>pr,su;vector<int>lo,hi;
struct Rng{uint64_t s;uint64_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return s*0x2545F4914F6CDD1Dull;}int r(int n){return (next()>>33)%n;}double u(){return (next()>>11)*0x1p-53;}}rg;
double evalF(const vector<int>&p,double*pg=0){double g=0,e=0;ll c=L0,co=0;for(int k=0;k<N;k++){int v=p[k];if(k){g+=S[p[k-1]*N+v];e+=R[p[k-1]*N+v];}co+=c*PI[v]+O[v]*PO[v];c+=O[v];}if(pg)*pg=g;if(co>B)return -1e9;return log(max(1.,Qs+g))-double(co)/B-.002*e;}
bool ok(const vector<int>&p){static vector<int>q;q.assign(N,0);for(int k=0;k<N;k++)q[p[k]]=k;for(int k=0;k<N;k++){int v=p[k];if(k<lo[v]||k>hi[v])return false;for(int u:pr[v])if(q[u]>k)return false;}return true;}
// maximise; a[i][j]; returns row->col
vector<int> lap(int m,const vector<double>&a){
 const double INF=1e18;vector<double>u(m+1),v(m+1),mn(m+1);vector<int>p(m+1),way(m+1);vector<char>us(m+1);
 for(int i=1;i<=m;i++){p[0]=i;int j0=0;fill(mn.begin(),mn.end(),INF);fill(us.begin(),us.end(),0);
  do{us[j0]=1;int i0=p[j0],j1=0;double d=INF;const double*r=&a[(i0-1)*m];
   for(int j=1;j<=m;j++)if(!us[j]){double c=-r[j-1]-u[i0]-v[j];if(c<mn[j])mn[j]=c,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}
   for(int j=0;j<=m;j++)if(us[j])u[p[j]]+=d,v[j]-=d;else mn[j]-=d;j0=j1;}while(p[j0]);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int>c(m);for(int j=1;j<=m;j++)c[p[j]-1]=j-1;return c;}
int main(int c,char**v){
 FILE*f=fopen(v[1],"r");double secs=atof(v[3]);rg.s=strtoull(v[4],0,10)*2654435761ull+7;
 if(fscanf(f,"%d%lld%lld",&N,&L0,&B)!=3)return 1;O.resize(N);PI=PO=O;for(int i=0;i<N;i++){double q;if(fscanf(f,"%lf%lld%lld%lld",&q,&O[i],&PI[i],&PO[i])!=4)return 1;Qs+=q;}
 S.resize(N*N);R=S;for(auto&x:S)if(fscanf(f,"%lf",&x)!=1)return 1;for(auto&x:R)if(fscanf(f,"%lf",&x)!=1)return 1;
 int M;if(fscanf(f,"%d",&M)!=1)return 1;pr.resize(N);su=pr;while(M--){int a,b;if(fscanf(f,"%d%d",&a,&b)!=2)return 1;su[a-1].push_back(b-1);pr[b-1].push_back(a-1);}
 lo.resize(N);hi=lo;for(int i=0;i<N;i++){if(fscanf(f,"%d%d",&lo[i],&hi[i])!=2)return 1;lo[i]--;hi[i]--;}fclose(f);
 f=fopen(v[2],"r");vector<int>p(N);for(auto&x:p){if(fscanf(f,"%d",&x)!=1)return 1;x--;}fclose(f);
 double g,F=evalF(p,&g),F0=F,U=Qs+100.*(N-1);auto pts=[&](double F){return 100*exp(F)/U;};
 if(!ok(p)){puts("bad route");return 1;}
 auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 long laps=0,imp=0,tried=0;map<int,int>cyc;double last=0;

 // rows: removed pieces of mixed length, then blanks.  columns: vacated slots, then open links between kept neighbours.
 // a blank in a vacated slot closes the gap; a piece in an open link is an insertion.
 long opened=0,badw=0;double sumgain=0;
 while(el()<secs){
  double dens=.2+.7*rg.u();int mode=rg.r(4);
  vector<pair<int,int>>pc;vector<int>open;int k=0;bool prevKept=false;
  while(k<N){
   if(prevKept&&rg.u()<dens&&k<N-1){int r=rg.r(100),L=mode==0?1:r<50?1:r<70?2:r<80?3:4+rg.r(5);L=min(L,N-1-k);if(L<1)L=1;pc.push_back({k,L});k+=L;prevKept=false;}
   else{if(prevKept)open.push_back(k);prevKept=true;k++;}
  }
  int m=pc.size();if(m<3)continue;shuffle(open.begin(),open.end(),default_random_engine(rg.next()));
  int e=min((int)open.size(),max(4,min(260-m,m)));open.resize(e);int n=m+e;
  double sl=1/max(1.,Qs+g);
  vector<ll>A(N+1),P(N+1);A[0]=L0;P[0]=0;for(int i=0;i<N;i++)A[i+1]=A[i]+O[p[i]],P[i+1]=P[i]+PI[p[i]];
  vector<int>q(N);for(int i=0;i<N;i++)q[p[i]]=i;
  auto w=[&](int a,int b){return S[a*N+b]*sl-.002*R[a*N+b];};
  vector<double>a(n*n,-1e6);const int tol=6;
  // slot j: left neighbour position l[j], right neighbour position r[j], place index at[j]
  vector<int>sl_(n),sr_(n);for(int j=0;j<m;j++)sl_[j]=pc[j].first-1,sr_[j]=pc[j].first+pc[j].second;for(int j=0;j<e;j++)sl_[m+j]=open[j]-1,sr_[m+j]=open[j];
  for(int i=0;i<m;i++){int x=pc[i].first,L=pc[i].second;ll o=A[x+L]-A[x],nn=P[x+L]-P[x];int l=0,h=N;for(int z=0;z<L;z++){int y=p[x+z];l=max(l,lo[y]-z);h=min(h,hi[y]-z);for(int u:pr[y])if(q[u]<x)l=max(l,q[u]+1);for(int u:su[y])if(q[u]>=x+L)h=min(h,q[u]-1);}
   int h1=p[x],h2=p[x+L-1];
   for(int j=0;j<n;j++){int y=sl_[j]+1,y2=sr_[j];if(j!=i&&(y<l-tol||(y>x?y-L:y)>h+tol))continue;double ca=0;
     if(j!=i){if(y>x)ca=double(A[y2]-A[x+L])*nn-double(P[y2]-P[x+L])*o;else ca=-(double(A[x]-A[y])*nn-double(P[x]-P[y])*o);}
     a[i*n+j]=w(p[sl_[j]],h1)+w(h2,p[sr_[j]])-ca/B;}}
  for(int j=0;j<n;j++){double z=w(p[sl_[j]],p[sr_[j]]);for(int i=m;i<n;i++)a[i*n+j]=z;}
  auto to=lap(n,a);laps++;double gain=0;for(int i=0;i<n;i++)gain+=a[i*n+to[i]];for(int i=0;i<n;i++)gain-=a[i*n+i];
  if(gain<1e-10)continue;tried++;sumgain+=gain;
  // components: follow slots
  vector<int>in(n);for(int i=0;i<n;i++)in[to[i]]=i;
  vector<vector<int>>comp;vector<char>seen(n,0);
  for(int i=0;i<m;i++)if(!seen[i]&&to[i]!=i){vector<int>c;int x=i;while(x<m&&!seen[x]){seen[x]=1;c.push_back(x);x=to[x]<m?to[x]:n;}
    x=in[i];while(x<m&&!seen[x]){seen[x]=1;c.push_back(x);x=in[x];}comp.push_back(c);}
  auto build=[&](const vector<char>&on){ // apply selected pieces' moves
   vector<int>fill(n,-1);for(int j=0;j<m;j++)fill[j]=j;for(int i=0;i<m;i++)if(on[i])fill[i]=-1;for(int i=0;i<m;i++)if(on[i])fill[to[i]]=i;
   vector<int>slotAt(N+1,-1);for(int j=0;j<n;j++)slotAt[sl_[j]+1]=j;
   vector<int>z;int k=0;while(k<N){int j=slotAt[k];if(j>=0){if(fill[j]>=0)for(int t=0;t<pc[fill[j]].second;t++)z.push_back(p[pc[fill[j]].first+t]);if(j<m){k+=pc[j].second;}}if(k<N){z.push_back(p[k]);k++;}}
   return z;};
  auto test=[&](const vector<char>&on){auto z=build(on);if((int)z.size()!=N){puts("size");exit(1);}if(!ok(z)){badw++;return false;}double g2,f2=evalF(z,&g2);if(f2>F+1e-12){p=z;F=f2;g=g2;return true;}return false;};
  vector<char>all(n,0);for(auto&c:comp)for(int x:c)all[x]=1;bool done=false;
  if(test(all)){done=true;for(auto&c:comp)cyc[c.size()]++;}
  else for(auto&c:comp){vector<char>u(n,0);for(int x:c)u[x]=1;if(test(u)){done=true;cyc[c.size()]++;break;}}
  if(done)imp++,last=el();
 }
 printf("infeasible %ld ",badw);
 printf("%.4f -> %.4f (%+.4f) laps %ld proposed %ld improved %ld last %.1fs cycles",pts(F0),pts(F),pts(F)-pts(F0),laps,tried,imp,last);for(auto&x:cyc)printf(" %d:%d",x.first,x.second);puts("");
 if(c>5){f=fopen(v[5],"w");for(int i=0;i<N;i++)fprintf(f,"%d%c",p[i]+1,i+1<N?' ':'\n');fclose(f);}
}
