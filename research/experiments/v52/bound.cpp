// Upper bound on F = log(Q+G) - C/B - .002R for a solved instance.
// log is concave, so log(Q+G) <= log(Q+G0) + (G-G0)/(Q+G0) at the solution's G0.
// Then the adjacency part is bounded by a max-weight assignment (path via a dummy
// node) and the cost part by Smith's rule with all constraints dropped.
// usage: bound INSTANCE OUTPUT   -> prints F, bound pieces and gaps.
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;
int main(int c,char**v){
 ifstream in(v[1]),out(v[2]);int n;long long I,B;in>>n>>I>>B;
 vector<double>q(n+1);vector<long long>L(n+1),pi(n+1),po(n+1);double Q=0;
 for(int i=1;i<=n;i++){in>>q[i]>>L[i]>>pi[i]>>po[i];Q+=q[i];}
 vector<vector<double>>g(n+1,vector<double>(n+1)),r=g;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)in>>g[i][j];
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)in>>r[i][j];
 vector<int>o(n+1);for(int k=1;k<=n;k++)out>>o[k];
 long long ctx=I,C=0;double G=0,R=0;
 for(int k=1;k<=n;k++){int a=o[k];C+=pi[a]*ctx+po[a]*L[a];ctx+=L[a];if(k<n){G+=g[a][o[k+1]];R+=r[a][o[k+1]];}}
 double F=log(Q+G)-(double)C/B-.002*R, s=1/(Q+G);
 // max-weight assignment on n+1 nodes (0 = dummy), Hungarian (min form)
 int m=n+1;const double INF=1e18;
 auto w=[&](int i,int j)->double{if(i==j)return INF;if(i==0||j==0)return 0;return -(g[i][j]*s-.002*r[i][j]);};
 vector<double>U(m+1),V(m+1),mn(m+1);vector<int>P(m+1),way(m+1);vector<char>used(m+1);
 for(int i=1;i<=m;i++){P[0]=i;int j0=0;fill(mn.begin(),mn.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=P[j0],j1=0;double d=INF;
   for(int j=1;j<=m;j++)if(!used[j]){double cur=w(i0-1,j-1)-U[i0]-V[j];if(cur<mn[j])mn[j]=cur,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}
   for(int j=0;j<=m;j++)if(used[j])U[P[j]]+=d,V[j]-=d;else mn[j]-=d;j0=j1;}while(P[j0]);
  do{int j1=way[j0];P[j0]=P[j1];j0=j1;}while(j0);}
 double AP=0;for(int j=1;j<=m;j++)AP-=w(P[j]-1,j-1);
 double adjSol=G*s-.002*R;
 // Smith lower bound on cost
 vector<int>id(n);iota(id.begin(),id.end(),1);
 sort(id.begin(),id.end(),[&](int a,int b){return (__int128)L[a]*pi[b]<(__int128)L[b]*pi[a];});
 long long cx=I,Cm=0;for(int a:id){Cm+=pi[a]*cx+po[a]*L[a];cx+=L[a];}
 double gapAdj=AP-adjSol,gapC=(double)(C-Cm)/B;
 printf("%s N=%d F=%.5f  C/B=%.4f  CminSmith/B=%.4f  gapC=%.5f  adjSol=%.5f AP=%.5f gapAdj=%.5f  bound-F=%.5f  G/(Q+G)=%.3f\n",
  v[1],n,F,(double)C/B,(double)Cm/B,gapC,adjSol,AP,gapAdj,gapAdj+gapC,G/(Q+G));
}
