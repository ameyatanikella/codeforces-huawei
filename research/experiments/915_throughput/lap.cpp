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
 while(el()<secs){
  int L=rg.u()<.55?1:rg.u()<.5?2:3+rg.r(4);double dens=.25+.75*rg.u();
  vector<int>st;int k=1+rg.r(L+1);
  while(k+L<N){ if(rg.u()<dens)st.push_back(k),k+=L+1;else k++; if(rg.u()<.15)k+=rg.r(3);}
  int m=st.size();if(m<2)continue;
  double sl=1/max(1.,Qs+g);
  vector<ll>A(N+1),P(N+1);A[0]=L0;for(int i=0;i<N;i++)A[i+1]=A[i]+O[p[i]],P[i+1]=P[i]+PI[p[i]];
  vector<int>q(N);for(int i=0;i<N;i++)q[p[i]]=i;
  auto w=[&](int a,int b){return S[a*N+b]*sl-.002*R[a*N+b];};
  vector<double>a(m*m);
  for(int i=0;i<m;i++){int x=st[i];ll o=A[x+L]-A[x],n=P[x+L]-P[x];int l=0,h=N;for(int z=0;z<L;z++){int y=p[x+z];l=max(l,lo[y]-z);h=min(h,hi[y]-z);for(int u:pr[y])if(q[u]<x)l=max(l,q[u]+1);for(int u:su[y])if(q[u]>=x+L)h=min(h,q[u]-L+ (q[u]>x?L-1:0));}
   int h1=p[x],h2=p[x+L-1];
   for(int j=0;j<m;j++){int y=st[j];double r=-1e6;if(i==j||(y>=l&&y<=h)){
     // cost of the piece when it takes slot y; the other pieces stay where they are
     double ca;if(y>x)ca=double(A[y+L]-A[x+L])*n-double(P[y+L]-P[x+L])*o;else if(y<x)ca=-(double(A[x]-A[y])*n-double(P[x]-P[y])*o);else ca=0;
     r=w(p[y-1],h1)+w(h2,p[y+L])-ca/B;}a[i*m+j]=r;}}
  auto to=lap(m,a);laps++;double gain=0;for(int i=0;i<m;i++)gain+=a[i*m+to[i]]-a[i*m+i];
  if(gain<1e-10)continue;tried++;
  // try whole permutation, then single cycles
  vector<int>base=p;auto apply=[&](const vector<char>&use,const vector<int>&from){vector<int>z=from;for(int i=0;i<m;i++)if(use[i])for(int t=0;t<L;t++)z[st[to[i]]+t]=base[st[i]+t];return z;};
  vector<char>all(m,1);auto z=apply(all,p);double g2,f2=ok(z)?evalF(z,&g2):-1e9;bool done=false;
  vector<char>seen(m,0);vector<pair<double,vector<char>>>cs;
  for(int i=0;i<m;i++)if(!seen[i]&&to[i]!=i){vector<char>u(m,0);int j=i,n=0;while(!seen[j]){seen[j]=u[j]=1;j=to[j];n++;}u[0]=u[0];cs.push_back({n,u});}
  if(f2>F+1e-12){p=z;F=f2;g=g2;done=true;for(auto&x:cs)cyc[(int)x.first]++;}
  else for(auto&x:cs){auto y=apply(x.second,p);double g3,f3=ok(y)?evalF(y,&g3):-1e9;if(f3>F+1e-12){p=y;F=f3;g=g3;done=true;cyc[(int)x.first]++;}}
  if(done)imp++,last=el();
 }
 printf("%.4f -> %.4f (%+.4f) laps %ld proposed %ld improved %ld last %.1fs cycles",pts(F0),pts(F),pts(F)-pts(F0),laps,tried,imp,last);for(auto&x:cyc)printf(" %d:%d",x.first,x.second);puts("");
 if(c>5){f=fopen(v[5],"w");for(int i=0;i<N;i++)fprintf(f,"%d%c",p[i]+1,i+1<N?' ':'\n');fclose(f);}
}
