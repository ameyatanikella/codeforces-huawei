// Probe: does any single segment reversal p[i..j] (len>=3) improve a v38 output?
// Exact F, windows, precedence and budget.  usage: revprobe INSTANCE OUTPUT
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
int main(int c,char**v){
 ifstream in(v[1]),out(v[2]);int n;long long I,B;in>>n>>I>>B;
 vector<double>q(n+1);vector<long long>L(n+1),pi(n+1),po(n+1);double Q=0;
 for(int i=1;i<=n;i++){in>>q[i]>>L[i]>>pi[i]>>po[i];Q+=q[i];}
 vector<vector<double>>g(n+1,vector<double>(n+1)),r=g;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)in>>g[i][j];
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)in>>r[i][j];
 int m;in>>m;vector<vector<char>>pr(n+1,vector<char>(n+1,0));
 for(int k=0;k<m;k++){int a,b;in>>a>>b;pr[a][b]=1;}
 vector<int>lo(n+1),hi(n+1);for(int i=1;i<=n;i++)in>>lo[i]>>hi[i];
 vector<int>o(n);for(int k=0;k<n;k++)out>>o[k];
 auto F=[&](const vector<int>&p,bool&ok)->double{
  long long ctx=I,C=0;double G=0,R=0;
  for(int k=0;k<n;k++){int a=p[k];C+=pi[a]*ctx+po[a]*L[a];ctx+=L[a];if(k+1<n){G+=g[a][p[k+1]];R+=r[a][p[k+1]];}}
  ok=C<=B;return log(Q+G)-(double)C/B-.002*R;};
 bool ok;double F0=F(o,ok);
 int imp=0,feas=0;double best=0;int bi=-1,bj=-1;
 vector<int>p=o;
 for(int i=0;i<n;i++)for(int j=i+2;j<n;j++){
  bool good=true;
  for(int k=i;k<=j&&good;k++){int a=o[i+j-k],pos=k+1;if(pos<lo[a]||pos>hi[a])good=false;}
  if(!good)continue;
  for(int x=i;x<=j&&good;x++)for(int y=x+1;y<=j;y++)if(pr[o[x]][o[y]]){good=false;break;}
  if(!good)continue;
  p=o;reverse(p.begin()+i,p.begin()+j+1);
  double f=F(p,ok);if(!ok)continue;feas++;
  if(f>F0+1e-12){imp++;if(f-F0>best)best=f-F0,bi=i,bj=j;}
 }
 printf("%-16s F=%.5f feasibleRev=%d improving=%d bestdF=%.6f len=%d\n",v[1]+string(v[1]).rfind('/')+1,F0,feas,imp,best,bj-bi+1);
}
