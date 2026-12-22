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
#include <array>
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

 // exhaustive non-adjacent block exchange: A X B Y C -> A Y B X C
 vector<double>A(N+1),P(N+1),W((N+1)*(N+1));double best=0;long pos=0,feas=0;
 for(int round=0;round<50;round++){
  double sl=1/max(1.,Qs+g);A[0]=P[0]=0;for(int i=0;i<N;i++)A[i+1]=A[i]+O[p[i]],P[i+1]=P[i]+PI[p[i]];
  // link between position a (as left end) and position b (as right end); N = open end
  auto w=[&](int a,int b)->double{return a<0||b>=N?0.:S[p[a]*N+p[b]]*sl-.002*R[p[a]*N+p[b]];};
  for(int a=0;a<=N;a++)for(int b=0;b<=N;b++)W[a*(N+1)+b]=w(a-1,b);
  vector<int>sr((N+1)*(N+1),N),sl2((N+1)*(N+1),N); // min slack to the right / left over [a,b)
  for(int a=0;a<N;a++)for(int b=a+1;b<=N;b++){int v=p[b-1];sr[a*(N+1)+b]=min(sr[a*(N+1)+b-1],hi[v]-(b-1));sl2[a*(N+1)+b]=min(sl2[a*(N+1)+b-1],(b-1)-lo[v]);}
  best=1e-10;pos=feas=0;vector<pair<double,array<int,4>>>top;double near=-1e9;
  // cuts c1<c2<c3<c4 : X=[c1,c2) B=[c2,c3) Y=[c3,c4)
  for(int c1=0;c1<N-2;c1++)for(int c3=c1+2;c3<N;c3++){
   double g1=W[c1*(N+1)+c3]+W[c3*(N+1)+c1]-W[c1*(N+1)+c1]-W[c3*(N+1)+c3];
   for(int c2=c1+1;c2<c3;c2++){
    int rx=sr[c1*(N+1)+c2],rb=sr[c2*(N+1)+c3],lb=sl2[c2*(N+1)+c3],lx=c2-c1,lB=c3-c2;if(rx<=lB)continue;
    double ox=A[c2]-A[c1],px=P[c2]-P[c1],ob=A[c3]-A[c2],pb=P[c3]-P[c2];const double*w2=&W[c2*(N+1)];double w22=w2[c2];
    int last=min(N,c3+rx-lB);
    for(int c4=c3+1;c4<=last;c4++){
     int ly=c4-c3,sh=ly-lx;if(sl2[c3*(N+1)+c4]<lx+lB)break;if(sh>rb||-sh>lb)continue;
     double oy=A[c4]-A[c3],py=P[c4]-P[c3];
     // new links: (c1-1)->c3 , (c4-1)->c2 , (c3-1)->c1 , (c2-1)->c4
     double z=g1+W[c4*(N+1)+c2]+w2[c4]-w22-W[c4*(N+1)+c4]-(oy*(pb+px)+ob*px-ox*(pb+py)-ob*py)/B;
     if(z>-1e-4){pos++;if(z>near)near=z;if(z>1e-10&&top.size()<200000)top.push_back({z,{c1,c2,c3,c4}});}
    }}}
  sort(top.begin(),top.end(),[](auto&a,auto&b){return a.first>b.first;});bool imp=false;
  for(auto&[z,q]:top){vector<int>y(p.begin(),p.begin()+q[0]);y.insert(y.end(),p.begin()+q[2],p.begin()+q[3]);y.insert(y.end(),p.begin()+q[1],p.begin()+q[2]);y.insert(y.end(),p.begin()+q[0],p.begin()+q[1]);y.insert(y.end(),p.begin()+q[3],p.end());
   if(!ok(y))continue;feas++;double g2,f2=evalF(y,&g2);if(f2>F+1e-12){p=y;F=f2;g=g2;imp=true;break;}}
  printf("round %d: within 1e-4: %ld, positive %zu, feasible+ %ld, best raw %.2e -> %.4f\n",round,pos,top.size(),feas,near,pts(F));
  if(!imp)break;
 }
 printf("%.4f -> %.4f\n",pts(F0),pts(F));
 if(c>5){f=fopen(v[5],"w");for(int i=0;i<N;i++)fprintf(f,"%d%c",p[i]+1,i+1<N?' ':'\n');fclose(f);}
}
