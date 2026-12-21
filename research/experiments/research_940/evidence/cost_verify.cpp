#define main solver_main
#include "cost_experiment.cpp"
#undef main
#include <cassert>
int main(){RNG rng(9400017);long cases=0,arcs=0,perms=0;
for(int t=0;t<250;++t){N=2+rng.range(7);O.resize(N);PIN.resize(N);POUT.assign(N,0);L0=0;
for(int i=0;i<N;++i){O[i]=rng.range(50001);PIN[i]=rng.range(10001);if(t%3==0)O[i]%=3;if(t%5==0)PIN[i]%=3;}
if(t%7==0)O[0]=PIN[0]=0;
buildEdgeCostPenalty();vector<int>p(N);iota(p.begin(),p.end(),0);ll best=LLONG_MAX;vector<ll>edge(N*N,LLONG_MAX);
do{ll c=fullCost(p);best=min(best,c);for(int i=0;i<N-1;++i)edge[p[i]*N+p[i+1]]=min(edge[p[i]*N+p[i+1]],c);++perms;}while(next_permutation(p.begin(),p.end()));
for(int a=0;a<N;++a)for(int b=0;b<N;++b)if(a!=b){assert(edgeCostPenalty[a*N+b]>=0);assert(edgeCostPenalty[a*N+b]==edge[a*N+b]-best);++arcs;}
++cases;}
printf("PASS %ld cases, %ld forced arcs, %ld exhaustive permutations, including zero prices/outputs.\n",cases,arcs,perms);
}
