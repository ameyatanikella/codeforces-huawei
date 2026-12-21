#define main solve_problem
#include "../../solver_v3.cpp"
#undef main
#include <cassert>
int main() {
    T_START=chrono::steady_clock::now();
    RNG rng(75007);
    int checks=0, exact=0, list=0;
    for (int run=0;run<110;++run) {
        N=run<24 ? 7 : 12+rng.range(22); L0=1+rng.range(300); O.resize(N); PIN.resize(N); POUT.resize(N);
        Qsum=0; S.resize(N*N); R.resize(N*N); pred.assign(N,{});succ.assign(N,{});
        lo.resize(N);hi.resize(N);
        vector<int> route(N);iota(route.begin(),route.end(),0);
        for (int k=N-1;k>0;--k) swap(route[k],route[rng.range(k+1)]);
        for (int k=0;k<N;++k) {
            int v=route[k]; Qsum+=rng.range(100); O[v]=rng.range(90); PIN[v]=1+rng.range(40); POUT[v]=1+rng.range(40);
            lo[v]=rng.range(k+1);hi[v]=k+rng.range(N-k);
            for (int t=0;t<k;++t) if (!rng.range(9)) {pred[v].push_back(route[t]);succ[route[t]].push_back(v);}
        }
        for (auto& v:S) v=100*rng.uni();for (auto& v:R) v=rng.uni();
        B=fullCost(route);U=Qsum+100.*(N-1); QG_EST=Qsum+50*N;
        propagateWindows();makeCandidates();BEST=State();BEST_F=-INFINITY;
        auto p=scheduleBy([](int,int v){return smithRatio(v);});
        assert(validOrder(p));++list;
        State s;s.init(route);offerBest(s);
        if (N==7) {
            double best=-INFINITY; ll minCost=B+1;
            vector<int> q(N);iota(q.begin(),q.end(),0);
            do {if(validOrder(q)&&fullCost(q)<=B){best=max(best,scoreF(q));minCost=min(minCost,fullCost(q));}}while(next_permutation(q.begin(),q.end()));
            State budget=s; budget.cost=B+1; exactBudget(budget); assert(budget.cost==minCost && validOrder(budget.p)); assert(smallSearch(s,1e9));assert(abs(BEST_F-best)<1e-10);++exact;
        }
        for (int t=0;t<3200;++t) {
            Move m;if (!propose(s,rng,m))continue;
            State c=s;applyMove(c,m);
            assert(feasibleMove(s,m)==validOrder(c.p));assert(fullCost(c.p)==c.cost);
            double g,e;fullGE(c.p,g,e);assert(abs(g-c.G)<1e-6&&abs(e-c.E)<1e-8);
            if(validOrder(c.p)&&c.cost<=B&&rng.range(4)==0)s=std::move(c);
            ++checks;
        }
        for(int i=0;i<10;++i) {
            vector<double> weights((N+1)*(N+1),0);
            for(int a=0;a<N;++a)for(int b=0;b<N;++b)weights[a*(N+1)+b]=sv(a,b)/max(1.,Qsum+s.G)-.002*rv(a,b);
            exchangePass(s,weights,1,1e9);
            assert(validOrder(s.p)&&s.cost<=B);

            double old=s.F();
            mergeChains(s,rng,0,N,1);assert(validOrder(s.p)&&s.cost<=B&&s.F()+1e-9>=old);
            frontierSearch(s,rng,6,1+rng.range(5),1,1e9);assert(validOrder(s.p)&&s.cost<=B&&s.F()+1e-9>=old);
            assignFragments(s,rng,1+rng.range(4),1);assert(validOrder(s.p)&&s.cost<=B&&s.F()+1e-9>=old);
        }
    }
    printf("checked %d move deltas and feasibility predicates, %d list schedules, %d brute-force optima\n",checks,list,exact);
}
