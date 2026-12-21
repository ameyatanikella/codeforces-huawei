#define main solver_main
#include "bound_probe.cpp"
#undef main
#include <cassert>
int main(){RNG rng(9400041);long cases=0,perms=0,forced=0;for(int trial=0;trial<80;++trial){
N=2+rng.range(7);L0=rng.range(200001);O.resize(N);PIN.resize(N);POUT.resize(N);lo.assign(N,0);hi.assign(N,N-1);pred.assign(N,{});succ.assign(N,{});topo.resize(N);iota(topo.begin(),topo.end(),0);SR.assign(N*N,0);Qsum=1+rng.range(100*N);for(int i=0;i<N;++i){O[i]=rng.range(50001);PIN[i]=rng.range(10001);POUT[i]=rng.range(10001);}for(int i=0;i<N;++i)for(int j=0;j<N;++j)if(i!=j)SR[i*N+j]=rng.range(100001)|(rng.range(1001)<<17);B=1000000000000LL;U=Qsum+100.*(N-1);INV_B=1./B;QG_EST=Qsum+50.*N;double aw=0;cycleCoverPath(aw);buildEdgeCostPenalty();ll cmin=0;for(int a=0;a<N;++a){cmin+=L0*PIN[a]+O[a]*POUT[a];for(int b=a+1;b<N;++b)cmin+=min(O[a]*PIN[b],O[b]*PIN[a]);}double ub=log(QG_EST)-1+Qsum/QG_EST+aw/QG_EST-double(cmin)/B;vector<int>p(N);iota(p.begin(),p.end(),0);do{double f=scoreF(p);assert(f<=ub+1e-8);for(int i=0;i<N-1;++i){int a=p[i],b=p[i+1];double rc=-wEdge(a,b)-candidateRowDual[a+1]-candidateDual[b+1];double eub=ub-rc/QG_EST-double(edgeCostPenalty[a*N+b])/B;assert(f<=eub+1e-8);++forced;}++perms;}while(next_permutation(p.begin(),p.end()));++cases;}
printf("PASS %ld cases, %ld routes, %ld forced-edge upper-bound checks.\n",cases,perms,forced);}
