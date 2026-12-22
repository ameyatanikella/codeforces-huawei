// assignment neighbourhood on a finished route: lift k equal-length blocks, reassign them to the k places exactly (linearised cost), accept exact improvements
#include <bits/stdc++.h>
using namespace std;typedef long long ll;typedef double D;
int N;ll L0,B;vector<D>Qv;vector<ll>O,PI,PO_;vector<vector<D>>S,R;vector<vector<int>>pred,succ;vector<int>lo,hi;D QS=0;ll fixedc=0;
D F(const vector<int>&p){D g=0,e=0;ll t=L0,c=fixedc;for(int i=0;i<N;i++){if(i)g+=S[p[i-1]][p[i]],e+=R[p[i-1]][p[i]];c+=t*PI[p[i]];t+=O[p[i]];}if(c>B)return -1e9;return log(QS+g)-D(c)/B-.002*e;}
bool ok(const vector<int>&p){vector<int>q(N);for(int i=0;i<N;i++){q[p[i]]=i;if(i<lo[p[i]]||i>hi[p[i]])return false;}for(int a=0;a<N;a++)for(int b:succ[a])if(q[a]>=q[b])return false;return true;}
// maximise: a[i][j] value of block i in place j ; returns place of each block
vector<int> lap(const vector<vector<D>>&a){int n=a.size();const D INF=1e18;vector<D>u(n+1),v(n+1);vector<int>p(n+1),way(n+1);for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<D>mn(n+1,INF);vector<char>us(n+1,0);do{us[j0]=1;int i0=p[j0],j1=0;D d=INF;for(int j=1;j<=n;j++)if(!us[j]){D c=-a[i0-1][j-1]-u[i0]-v[j];if(c<mn[j])mn[j]=c,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}for(int j=0;j<=n;j++)if(us[j])u[p[j]]+=d,v[j]-=d;else mn[j]-=d;j0=j1;}while(p[j0]);do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}vector<int>r(n);for(int j=1;j<=n;j++)r[p[j]-1]=j-1;return r;}
int main(int c,char**v){ifstream in(v[1]),so(v[2]);int rounds=atoi(v[3]);in>>N>>L0>>B;Qv.resize(N);O.resize(N);PI=PO_=O;for(int i=0;i<N;i++){in>>Qv[i]>>O[i]>>PI[i]>>PO_[i];QS+=Qv[i];fixedc+=O[i]*PO_[i];}
 S.assign(N,vector<D>(N));R=S;for(auto&r:S)for(D&x:r)in>>x;for(auto&r:R)for(D&x:r)in>>x;int M;in>>M;pred.resize(N);succ.resize(N);for(int i=0,a,b;i<M;i++){in>>a>>b;succ[a-1].push_back(b-1);pred[b-1].push_back(a-1);}lo.resize(N);hi=lo;for(int i=0;i<N;i++){in>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 vector<int>p(N);for(int&x:p){so>>x;x--;}mt19937_64 rng(5);D f=F(p),f0=f;const D U=QS+100.*(N-1);printf("start %.4f ok %d\n",100*exp(f)/U,ok(p));int imp=0;map<int,int>len;map<int,D>gainL;
 for(int it=0;it<rounds;it++){
  int L=vector<int>{1,1,1,2,2,3,4,5}[rng()%8];vector<int>q(N);for(int i=0;i<N;i++)q[p[i]]=i;D g=0;for(int i=1;i<N;i++)g+=S[p[i-1]][p[i]];const D iq=1/(QS+g);
  vector<ll>T(N+1),Q(N+1);T[0]=L0;for(int i=0;i<N;i++)T[i+1]=T[i]+O[p[i]];for(int i=N;i--;)Q[i]=Q[i+1]+PI[p[i]];
  vector<int>at;vector<char>sel(N,0);for(int i=rng()%3;i+L<=N;){bool good=true;for(int k=i;k<i+L&&good;k++){for(int z:pred[p[k]])good&=!sel[z];for(int z:succ[p[k]])good&=!sel[z];}if(good&&rng()%8){at.push_back(i);for(int k=i;k<i+L;k++)sel[p[k]]=1;i+=L+1;}else i++;}
  int k=at.size();if(k<2)continue;
  auto lk=[&](int a,int b){return a<0||b<0?0.:S[a][b]*iq-.002*R[a][b];};
  vector<vector<D>>a(k,vector<D>(k,-1e6));
  for(int b=0;b<k;b++){int s0=at[b];int l=0,h=N;vector<int>nd(p.begin()+s0,p.begin()+s0+L);ll pb=0,ob=0;for(int j=0;j<L;j++){int x=nd[j];pb+=PI[x];ob+=O[x];l=max(l,lo[x]-j);h=min(h,hi[x]-j);for(int z:pred[x])if(!sel[z])l=max(l,q[z]+1);for(int z:succ[x])if(!sel[z])h=min(h,q[z]-L);}
   for(int s=0;s<k;s++){int s1=at[s];if(s1<l||s1>h)continue;int pr=s1?p[s1-1]:-1,nx=s1+L<N?p[s1+L]:-1;
    // cost of block at place s: P*T(before s, own tokens excluded) + O*Q(after s)
    ll t=T[s1]-(s1>s0?ob:0),w=Q[s1+L]-(s1<s0?pb:0);a[b][s]=lk(pr,nd[0])+lk(nd[L-1],nx)-(D(pb)*t+D(ob)*w)/B;}}
  auto r=lap(a);vector<char>vis(k,0);
  for(int b=0;b<k;b++)if(!vis[b]){vector<int>cy;for(int x=b;!vis[x];x=r[x])vis[x]=1,cy.push_back(x);if(cy.size()<2)continue;vector<int>np=p;for(int x:cy)for(int j=0;j<L;j++)np[at[r[x]]+j]=p[at[x]+j];D nf=F(np);if(nf>f+1e-12&&ok(np)){len[cy.size()]++;gainL[cy.size()]+=nf-f;f=nf;p=np;imp++;}}
 }
 printf("end %.4f ok %d gain %.4f improvements %d |",100*exp(f)/U,ok(p),100*(exp(f)-exp(f0))/U,imp);for(auto&x:len)printf(" cycle%d x%d %.4f",x.first,x.second,100*exp(f0)/U*gainL[x.first]);puts("");
}
