from pathlib import Path
w=Path('/tmp/routing_direction_940');s=(w/'cost_experiment.cpp').read_text().replace('static vector<double> candidateDual;','static vector<double> candidateDual,candidateRowDual;').replace('if(n==N+1&&sign<0) candidateDual=v;','if(n==N+1&&sign<0){candidateDual=v;candidateRowDual=u;}')
p=s.index('// ---------------------------------------------------------------- main\n');s=s[:p]+r'''
static void reportBounds(){
    ifstream f(envs("ROUTE_PROBE_PATH",""));vector<int>route(N);for(int&i:route){f>>i;--i;}
    if(!f||!validOrder(route))throw runtime_error("Invalid probe route");
    double g,e;fullGE(route,g,e);double t=Qsum+g;if(t<=0)throw runtime_error("Zero numerator");
    double cost=fullCost(route),obj=scoreF(route);int covered=0;
    for(int i=0;i<N-1;++i)covered+=find(preferred[route[i]].begin(),preferred[route[i]].end(),route[i+1])!=preferred[route[i]].end();
    QG_EST=t;double aw=0;cycleCoverPath(aw);buildEdgeCostPenalty();
    ll cmin=0;for(int a=0;a<N;++a){cmin+=L0*PIN[a]+O[a]*POUT[a];for(int b=a+1;b<N;++b)cmin+=min(O[a]*PIN[b],O[b]*PIN[a]);}
    double ub=log(t)-1+Qsum/t+aw/t-double(cmin)/B;
    int possible=0,eliminated=0,budgetbad=0;
    for(int a=0;a<N;++a)for(int b=0;b<N;++b)if(candidateLegal[a*N+b]){
        ++possible;double rc=-wEdge(a,b)-candidateRowDual[a+1]-candidateDual[b+1];
        double edgeub=ub-rc/t-double(edgeCostPenalty[a*N+b])/B;
        if(edgeub<obj-1e-7)++eliminated;
        if(cmin+edgeCostPenalty[a*N+b]>B)++budgetbad;
    }
    printf("%d,%.10f,%.10f,%.8f,%.8f,%.8f,%d,%d,%d,%d\n",N,100*exp(obj)/U,100*exp(ub)/U,100*expm1(ub-obj),cost/B,double(cmin)/B,possible,eliminated,budgetbad,covered);
}
''' +s[p:];s=s.replace('    makeCandidates();\n','    makeCandidates();\n    reportBounds();return 0;\n',1);(w/'bound_probe.cpp').write_text('#include <fstream>\n#include <stdexcept>\n'+s)
