// apb CASE SOLUTION : how close is a route to the assignment bound on its links (cost and windows ignored)?
#include <bits/stdc++.h>
using namespace std;typedef double D;typedef long long ll;
int main(int c,char**v){ifstream f(v[1]);int n;ll L0,B;f>>n>>L0>>B;vector<D>Q(n);vector<ll>O(n),I(n),U(n);for(int i=0;i<n;i++)f>>Q[i]>>O[i]>>I[i]>>U[i];vector<vector<D>>G(n,vector<D>(n)),R=G;for(auto&r:G)for(D&x:r)f>>x;for(auto&r:R)for(D&x:r)f>>x;int M;f>>M;for(int i=0,a,b;i<M;i++)f>>a>>b;vector<int>lo(n),hi(n);for(int i=0;i<n;i++)f>>lo[i]>>hi[i];
 ifstream s(v[2]);vector<int>p;int x;while(s>>x)p.push_back(x-1);p.erase(p.begin(),p.end()-n);D qs=0,g=0,e=0;for(D x:Q)qs+=x;for(int i=0;i+1<n;i++)g+=G[p[i]][p[i+1]],e+=R[p[i]][p[i+1]];
 ll T=L0;D cost=0;for(int a:p)cost+=D(I[a])*T+D(U[a])*O[a],T+=O[a];
 D sl=1/(qs+g);int m=n+1;vector<vector<D>>a(m+1,vector<D>(m+1));for(int i=0;i<m;i++)for(int j=0;j<m;j++)a[i+1][j+1]=(i==n||j==n)?(i==j?1e6:0):(i==j?1e6:-(G[i][j]*sl-.002*R[i][j]));
 vector<D>u(m+1),w(m+1),mn(m+1);vector<int>P(m+1),way(m+1);for(int i=1;i<=m;i++){P[0]=i;int j0=0;fill(mn.begin(),mn.end(),1e18);vector<char>us(m+1);do{us[j0]=1;int i0=P[j0],j1=0;D d=1e18;for(int j=1;j<=m;j++)if(!us[j]){D q=a[i0][j]-u[i0]-w[j];if(q<mn[j])mn[j]=q,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}for(int j=0;j<=m;j++)if(us[j])u[P[j]]+=d,w[j]-=d;else mn[j]-=d;j0=j1;}while(P[j0]);do{int j1=way[j0];P[j0]=P[j1];j0=j1;}while(j0);}
 vector<int>nx(m+1);D ub=0,G2=0,E2=0;for(int j=1;j<=m;j++){nx[P[j]]=j;ub-=a[P[j]][j];if(P[j]<=n&&j<=n)G2+=G[P[j]-1][j-1],E2+=R[P[j]-1][j-1];}
 D cur=g*sl-.002*e;int cyc=0,same=0;vector<char>se(m+1);for(int i=1;i<=m;i++)if(!se[i]){cyc++;for(int j=i;!se[j];j=nx[j])se[j]=1;}for(int i=0;i+1<n;i++)same+=nx[p[i]+1]==p[i+1]+1;
 D F=log(qs+g)-cost/B-.002*e,U1=qs+100.*(n-1);printf("points %.4f | links: route G %.0f E %.1f, bound G %.0f E %.1f, link shortfall in F %.5f = %.3f points | bound has %d cycles, shares %d of %d links\n",100*exp(F)/U1,g,e,G2,E2,ub-cur,100*exp(F)/U1*(ub-cur),cyc,same,n-1);}
