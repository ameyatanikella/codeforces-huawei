#define main solver_main
#include "experiment.cpp"
#undef main
#include <cassert>
int main(){T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=false;RNG rng(9400003);long tests=0,legal=0;
 for(int trial=0;trial<100;++trial){
 N=trial<95?4+rng.range(70):500;L0=1+rng.range(200000);O.resize(N);PIN.resize(N);POUT.resize(N);lo.resize(N);hi.resize(N);pred.assign(N,{});succ.assign(N,{});SR.assign(N*N,0);Qsum=0;
 vector<int>p(N);iota(p.begin(),p.end(),0);for(int i=N-1;i>0;--i)swap(p[i],p[rng.range(i+1)]);
 for(int i=0;i<N;++i){int v=p[i];O[v]=trial%4? rng.range(50001):0;PIN[v]=1+rng.range(10000);POUT[v]=1+rng.range(10000);Qsum+=rng.range(100);lo[v]=trial%3?rng.range(i+1):0;hi[v]=trial%3?i+rng.range(N-i):N-1;
 for(int j=0;j<i;++j)if(trial%3 && rng.range(30)==0){succ[p[j]].push_back(v);pred[v].push_back(p[j]);}}
 for(int i=0;i<N;++i)for(int j=0;j<N;++j)if(i!=j)SR[i*N+j]=rng.range(100001)|(rng.range(1001)<<17);
 B=fullCost(p);INV_B=1.0/B;State state;state.init(p);
 for(int it=0;it<2000;++it){vector<int>cut;while(cut.size()<4){int x=rng.range(N+1);if(find(cut.begin(),cut.end(),x)==cut.end())cut.push_back(x);}sort(cut.begin(),cut.end());
 Move m{};m.type=2;m.a=cut[0];m.b=cut[1]*N+cut[2];m.c=cut[3]-1;deltaDistantBlocks(state,m);
 vector<int>expect=state.p;int a=cut[0],b=cut[1],c=cut[2],d=cut[3];int q=a;for(int h=c;h<d;++h)expect[q++]=state.p[h];for(int h=b;h<c;++h)expect[q++]=state.p[h];for(int h=a;h<b;++h)expect[q++]=state.p[h];
 State next=state;applyMove(next,m);assert(next.p==expect);assert(fullCost(next.p)==next.cost);double g,e;fullGE(next.p,g,e);assert(abs(g-next.G)<1e-6&&abs(e-next.E)<1e-8);
 bool valid=validOrder(next.p);assert(valid==feasibleMove(state,m));++tests;if(valid){++legal;if(rng.range(8)==0)state=next;}
 }
 }
 printf("PASS %ld distant-block moves, including %ld structurally feasible; order, cost, gain, risk and legality match full recomputation.\n",tests,legal);
}
