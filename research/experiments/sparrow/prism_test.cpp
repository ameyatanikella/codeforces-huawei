#include <vector>
#include <cstdlib>
#include <algorithm>
#include <cstdint>
#include <random>
#include <cstdio>
#include <numeric>
#include <cassert>
#include <cmath>
using namespace std;
using ll=long long;
int N,O[505],PIN[505],lo[505],hi[505];
double INV_B;
uint32_t junction[505][505];
#include "prism.inc"
// Independent enumeration: scan all three full input orders at every
// selection from the set of all permutations.
bool admissible(const vector<int>&a,const vector<int>&b,const vector<int>&c,const vector<int>&p,bool rev){
 bool taken[20]={};
 for(int i=0;i<N;i++){
  int u=p[rev?N-1-i:i];
  auto front=[&](const vector<int>&v){
   for(int j=0;j<N;j++){
    int w=v[rev?N-1-j:j];if(!taken[w])return w;
   }
   return -1;
  };
  if(taken[u]||(front(a)!=u&&front(b)!=u&&front(c)!=u))return false;
  taken[u]=true;
 }
 return true;
}
double evaluate(const vector<int>&p,double price,double inv,double debt){
 long long charge=0,edges=0;
 int risk=0,err=0;
 for(int i=0;i<N;i++){
  int u=p[i];
  for(int j=0;j<i;j++)charge+=ll(O[p[j]])*PIN[u];
  int violation=max({0,lo[u]-i,i-hi[u]});
  if(violation>(debt?8:0))return Prism::bad;
  err+=violation;
  if(i){
   unsigned m=junction[p[i-1]][u];
   edges+=m&524287;risk+=m>>19;
  }
 }
 return (edges*.001*inv)-.000002*risk-INV_B*price*charge-debt*err;
}
int main(){
 mt19937 rng(57932812);
 ll visited=0,possible=0,valid=0;int trials=0,empty=0;
 for(N=1;N<=8;N++)for(int h=0;h<124;h++){
  vector<int>x(N),y,c,p;
  iota(x.begin(),x.end(),0);shuffle(x.begin(),x.end(),rng);y=x;shuffle(y.begin(),y.end(),rng);c=x;if(h%7)shuffle(c.begin(),c.end(),rng);
  INV_B=1./(1.+ll(N)*N*1100000);
  double price=.5+rng()%1800*.001,inv=1./(60*N+19.),soft=h%3==1?.002:0.;
  for(int i=0;i<N;i++){
   int u=x[i];O[u]=1+rng()%5100;PIN[u]=1+rng()%1400;
   lo[u]=(h%4==0)?0:rng()%(i+1);hi[u]=(h%4==0)?N-1:i+rng()%(N-i);
   for(int j=0;j<N;j++)junction[u][j]=(rng()%100001)+((rng()%1001)<<19);
  }
  if(h%13==0&&N>1)lo[0]=lo[1]=hi[0]=hi[1]=0;
  for(int turn=0;turn<2;turn++){
   vector<int>z=x;iota(z.begin(),z.end(),0);
   double m=Prism::bad;
   do{
    ++visited;if(!admissible(x,y,c,z,turn))continue;
    ++possible;double v=evaluate(z,price,inv,soft);valid+=v>Prism::bad*.5;
    m=max(m,v);
   }while(next_permutation(z.begin(),z.end()));
   ++trials;
   double got=prism.solve(x,y,c,inv,price,turn,p,soft);
   if(m<Prism::bad*.5){++empty;assert(p.empty()&&got==Prism::bad);}
   else{
    assert(p.size()==x.size()&&admissible(x,y,c,p,turn));
    assert(abs(got-m)<1.e-9);
    assert(abs(evaluate(p,price,inv,soft)-m)<1.e-9);
   }
  }
 }
 printf("prism %d tests %lld permutations %lld in union family %lld legal %d infeasible %lld states\n",trials,visited,possible,valid,empty,prism.states);
}
