#define main solver_main
#include "dual_verify_source.cpp"
#undef main
#include <cassert>
int main(){RNG r(9400027);long cases=0,perms=0;for(int t=0;t<300;++t){int n=2+r.range(7);N=n-1;vector<double>w(n*n);for(double&v:w)v=(int(r.range(20001))-10000)*.001;auto p=assignment(w,n,-1);double val=0;for(int j=1;j<=n;++j){val-=w[(p[j]-1)*n+j-1];assert(abs(-w[(p[j]-1)*n+j-1]-verifyU[p[j]]-candidateDual[j])<1e-7);}for(int i=0;i<n;++i)for(int j=0;j<n;++j)assert(-w[i*n+j]-verifyU[i+1]-candidateDual[j+1]>-1e-7);vector<int>q(n);iota(q.begin(),q.end(),0);double opt=1e100;do{double x=0;for(int i=0;i<n;++i)x-=w[i*n+q[i]];opt=min(opt,x);++perms;}while(next_permutation(q.begin(),q.end()));assert(abs(val-opt)<1e-7);++cases;}printf("PASS %ld assignments, %ld permutations: optimal value, dual feasibility and complementary slackness.\n",cases,perms);}
