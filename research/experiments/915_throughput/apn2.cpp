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

 int mode=c>4?atoi(v[4]):0;double T=c>5?atof(v[5]):0;(void)T;ll solved=0;double kk=0;
 for(int it=0;it<rounds;it++){
  vector<int>q(N);for(int i=0;i<N;i++)q[p[i]]=i;D g=0;for(int i=1;i<N;i++)g+=S[p[i-1]][p[i]];const D iq=1/(QS+g);
  vector<ll>T(N+1),Q(N+1);T[0]=L0;for(int i=0;i<N;i++)T[i+1]=T[i]+O[p[i]];for(int i=N;i--;)Q[i]=Q[i+1]+PI[p[i]];
  // items: blocks of 0..3 agents separated by at least one fixed agent
  vector<int>at,ln;vector<char>sel(N,0);const int gap=mode&2?1+rng()%3:1;
  for(int i=rng()%3;i<=N;){int L=mode&1?vector<int>{0,1,1,1,1,2,2,3}[rng()%8]:vector<int>{0,1,1,1}[rng()%4];if(i+L>N)L=0;bool good=true;for(int k=i;k<i+L&&good;k++){for(int z:pred[p[k]])good&=!sel[z];for(int z:succ[p[k]])good&=!sel[z];}
   if(good){at.push_back(i);ln.push_back(L);for(int k=i;k<i+L;k++)sel[p[k]]=1;i+=L+gap;}else i++;}
  int k=at.size();if(k<2)continue;solved++;kk+=k;
  auto lk=[&](int a,int b){return a<0||b<0?0.:S[a][b]*iq-.002*R[a][b];};
  vector<vector<D>>a(k,vector<D>(k,-1e3));
  for(int b=0;b<k;b++){int s0=at[b],L=ln[b];int l=0,h=N;vector<int>nd(p.begin()+s0,p.begin()+s0+L);ll pb=0,ob=0;for(int j=0;j<L;j++){int x=nd[j];pb+=PI[x];ob+=O[x];l=max(l,lo[x]-j);h=min(h,hi[x]-j);for(int z:pred[x])if(!sel[z])l=max(l,q[z]+1);for(int z:succ[x])if(!sel[z])h=min(h,q[z]);}
   for(int s=0;s<k;s++){int s1=at[s];int pr=s1?p[s1-1]:-1,nx=s1+ln[s]<N?p[s1+ln[s]]:-1;if(!L){a[b][s]=lk(pr,nx);continue;}if(s!=b&&(s1<l||s1>h))continue;
    ll t=T[s1]-(s1>s0?ob:0),w=Q[s1+ln[s]]-(s1<s0?pb:0);a[b][s]=lk(pr,nd[0])+lk(nd[L-1],nx)-(D(pb)*t+D(ob)*w)/B;}}
  auto r=lap(a);vector<char>vis(k,0);
  for(int b=0;b<k;b++)if(!vis[b]){vector<int>cy;for(int x=b;!vis[x];x=r[x])vis[x]=1,cy.push_back(x);if(cy.size()<2)continue;
   vector<int>from(k);for(int x=0;x<k;x++)from[x]=x;for(int x:cy)from[r[x]]=x;vector<int>np;int cu=0;for(int s=0;s<k;s++){while(cu<at[s])np.push_back(p[cu++]);int x=from[s];for(int j=0;j<ln[x];j++)np.push_back(p[at[x]+j]);cu=at[s]+ln[s];}while(cu<N)np.push_back(p[cu++]);
   // positions of later rounds rely on the original list, so only one change per solve is applied
   D nf=F(np);if(nf>f+1e-12&&ok(np)){len[cy.size()]++;gainL[cy.size()]+=nf-f;f=nf;p=np;imp++;break;}}
 }
 printf("solved %lld avg k %.0f | ",solved,kk/max(1ll,solved));
 printf("end %.4f ok %d gain %.4f improvements %d |",100*exp(f)/U,ok(p),100*(exp(f)-exp(f0))/U,imp);for(auto&x:len)printf(" cycle%d x%d %.4f",x.first,x.second,100*exp(f0)/U*gainL[x.first]);puts("");
}
