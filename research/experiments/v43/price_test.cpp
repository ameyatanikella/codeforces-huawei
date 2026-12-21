// Compare the rank-band estimate with an independently billed displacement.
// A cut is before the job at index j in the original path. When u already
// precedes j, removing u shifts its insertion position to j-1.
#include <cassert>
#include <random>
#define main routeMain
#include SOLVER
#undef main

static ll bill(const vector<int>& p,int u=-1,int j=-1){
 ll ctx=L0,c=0;
 auto put=[&](int v){c+=ctx*PIN[v]+O[v]*POUT[v];ctx+=O[v];};
 for(int k=0;k<N;k++){
  if(k==j)put(u);
  if(p[k]!=u)put(p[k]);
 }
 return c;
}
static int rows=0,pairs=0,fallback=0,saturated=0,partial=0,extreme=0;
static void check(const State& s,double strength,double anchor){
 const double unit=.001+38*min(.01,s.invQG);
 const ll base=bill(s.p);
 assert(base==s.cost && base<=B);
 bandPrice.reset(s,strength,anchor);
 vector<int> jobs=s.p;
 if(N>64)jobs={s.p[0],s.p[1],s.p[N/3],s.p[N/2],s.p[N-2],s.p[N-1]};
 vector<vector<double>> ref(N);
 for(int u:jobs){
  // Enumerate slots allowed by the current positions of direct neighbors.
  vector<int> allowed;
  for(int j=lo[u];j<=hi[u];j++){
   bool ok=true;
   for(int v:pred[u])if(s.pos[v]>=j)ok=false;
   for(int v:succ[u])if(s.pos[v]<=j)ok=false;
   if(ok)allowed.push_back(j);
  }
  if(allowed.empty()){allowed.push_back(s.pos[u]);fallback++;}
  for(int k=0;k<N;k++){
   int j=allowed.front();
   for(int z:allowed)if(abs(z-k)<abs(j-k))j=z;
   ref[u].push_back(double(bill(s.p,u,j)-base)/B/unit+
                    anchor*abs(k-s.pos[u])/N+.13*abs(j-k));
  }
  double low=*min_element(ref[u].begin(),ref[u].end());
  for(double& f:ref[u])f-=low;
  for(int side=0;side<2;side++)for(int b=0;b<16;b++){
   double want=16000./1024;
   for(int k=0;k<N;k++)
    if((side?max(k-1,0):k)*16/N==b)want=min(want,ref[u][k]);
   int q=(side?bandPrice.right:bandPrice.left)[u][b];
   assert(q>=0&&q<=16000);
   // Each individual price is truncated to one grid interval.
   assert(q<=want*1024+1.e-6&&q>=want*1024-1.000001);
  }
  rows++;
 }
 for(int u:jobs)for(int v:jobs){
  // No stored profiles are used here. Try every pair of slots sharing
  // a band, before applying the three-unit cap on their combined price.
  double want=3.;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)
   if(i*16/N==max(0,j-1)*16/N)want=min(want,ref[u][i]+ref[v][j]);
  double got=bandPrice.charge(u,v);
  assert(isfinite(got)&&got>=0&&got<=3.*strength*unit+1.e-12);
  if(strength==0)assert(got==0);
  else{
   double error=(want-got/(strength*unit))*1024.;
   assert(error>=-1.e-6&&error<=2.000001);
   saturated+=got>=3.*strength*unit-1.e-12;
   partial+=got>0&&got<3.*strength*unit-1.e-12;
  }
  pairs++;
 }
 assert(s.cost==bill(s.p));
}
int main(){
 assert(bandPrice.charge(0,0)==0.);
 mt19937 rng(433043);
 for(int n:{1,2,3,8,15,16,17,31,49,50,51,64,87,497,500})for(int t=0;t<4;t++){
  N=n;L0=200000;
  O.resize(n);PIN.resize(n);POUT.resize(n);Qsum=t==2?0.:50.*n;
  SR.assign(n*n,t==2?0u:98000u);
  pred.assign(n,{});succ.assign(n,{});lo.assign(n,0);hi.assign(n,n-1);
  vector<int> p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);
  for(int i=0;i<n;i++){
   int u=p[i];
   O[u]=t==0?50000:t==2&&i%2?0:rng()%50001;
   PIN[u]=t==0?10000:1+rng()%10000;POUT[u]=10000;
   if(t==0||t==3)lo[u]=hi[u]=i;
   if(t==1)lo[u]=rng()%(i+1),hi[u]=i+rng()%(n-i);
  }
  int m=0;
  auto arc=[&](int i,int j){pred[p[j]].push_back(p[i]);succ[p[i]].push_back(p[j]);++m;};
  if(t==0||t==1)for(int d=1;d<n&&m<5000;d++)
   for(int i=0;i+d<n&&m<5000;i++)if(t==0||rng()%25==0)arc(i,i+d);
  if(t==3&&n>=3){
   arc(0,1);
   rotate(p.begin(),p.begin()+2,p.begin()+3); // a soft-window start, DAG still ordered
  }
  B=t==0?1000000000000000LL:bill(p);INV_B=1./B;
  State s;s.init(p);
  if(t==0&&n==500){
   assert(m==5000&&s.PO[n]==25000000&&s.PP[n]==5000000);extreme++;
  }
  check(s,.62,.42);
  check(s,t==1?0.:.85,t==2?0.:1.3);
 }
 assert(extreme&&fallback&&saturated&&partial);
 printf("LivePrice passed %d full-bill job profiles and %d link charges, including %d capped charges, %d interior charges and %d empty slot ranges. Limits N=500 and M=5000 covered.\n",rows,pairs,saturated,partial,fallback);
}
