// how good are single directed AB-cycles between two finished routes, with loose loops put back at the best place?
#include <bits/stdc++.h>
using namespace std;typedef long long ll;typedef double D;
int N;ll L0,B;vector<ll>O,PI,PO_;vector<vector<D>>S,R;vector<vector<int>>succ;vector<int>lo,hi;D QS=0;ll fixedc=0;
D F(const vector<int>&p){D g=0,e=0;ll t=L0,c=fixedc;for(int i=0;i<N;i++){if(i)g+=S[p[i-1]][p[i]],e+=R[p[i-1]][p[i]];c+=t*PI[p[i]];t+=O[p[i]];}return log(QS+g)-D(c)/B-.002*e;}
int viol(const vector<int>&p){vector<int>q(N);int v=0;for(int i=0;i<N;i++){q[p[i]]=i;v+=max(0,max(lo[p[i]]-i,i-hi[p[i]]));}for(int a=0;a<N;a++)for(int b:succ[a])if(q[a]>=q[b])v+=100000;return v;}
int main(int c,char**v){ifstream in(v[1]);D q;in>>N>>L0>>B;O.resize(N);PI=PO_=O;for(int i=0;i<N;i++){in>>q>>O[i]>>PI[i]>>PO_[i];QS+=q;fixedc+=O[i]*PO_[i];}
 S.assign(N,vector<D>(N));R=S;for(auto&r:S)for(D&x:r)in>>x;for(auto&r:R)for(D&x:r)in>>x;int M;in>>M;succ.resize(N);for(int i=0,a,b;i<M;i++){in>>a>>b;succ[a-1].push_back(b-1);}lo.resize(N);hi=lo;for(int i=0;i<N;i++){in>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 vector<vector<int>>P;for(int k=2;k<c;k++){ifstream so(v[k]);vector<int>p(N);for(int&x:p){so>>x;x--;}P.push_back(p);}
 const D U=QS+100.*(N-1);auto pt=[&](D f){return 100*exp(f)/U;};
 for(size_t x=0;x<P.size();x++)for(size_t y=0;y<P.size();y++)if(x!=y){auto&A=P[x],&Bp=P[y];D fa=F(A);
  vector<int>sa(N+1),sb(N+1),pb(N+1);auto links=[&](const vector<int>&p,vector<int>&s){s[N]=p[0];for(int i=0;i<N;i++)s[p[i]]=i+1<N?p[i+1]:N;};links(A,sa);links(Bp,sb);for(int i=0;i<=N;i++)pb[sb[i]]=i;
  vector<char>vis(N+1,0);int nc=0,ham=0,good=0,legal=0;vector<int>sz;D best=-9;vector<D>dl;string det;
  for(int u=0;u<=N;u++)if(!vis[u]&&sa[u]!=sb[u]){vector<int>cy;for(int z=u;!vis[z];z=pb[sa[z]])vis[z]=1,cy.push_back(z);nc++;sz.push_back(cy.size());
   vector<int>s=sa;for(int z:cy)s[z]=sb[z];
   // components
   vector<int>comp(N+1,-1);vector<vector<int>>loops;vector<int>path;for(int z=s[N];z!=N;z=s[z])path.push_back(z),comp[z]=0;comp[N]=0;for(int i=0;i<N;i++)if(comp[i]<0){vector<int>l;for(int z=i;comp[z]<0;z=s[z])comp[z]=1,l.push_back(z);loops.push_back(l);}
   if(loops.empty())ham++;int nl=loops.size();
   // insert loops, largest first, best place and rotation (exact cost, windows only counted at the end)
   sort(loops.begin(),loops.end(),[](auto&a,auto&b){return a.size()>b.size();});const D iq=1/(QS+90.*N);
   for(auto&l:loops){int m=l.size(),n=path.size();vector<ll>T(n+1),Qq(n+1);T[0]=L0;for(int i=0;i<n;i++)T[i+1]=T[i]+O[path[i]];Qq[n]=0;for(int i=n;i--;)Qq[i]=Qq[i+1]+PI[path[i]];ll ol=0,pl=0;for(int z:l)ol+=O[z],pl+=PI[z];
    D bv=-1e18;int bi=0,br=0;for(int r=0;r<m;r++){ll t=0,ci=0;for(int k=0;k<m;k++){int z=l[(r+k)%m];ci+=t*PI[z];t+=O[z];}int h=l[r],e=l[(r+m-1)%m];
     for(int i=0;i<=n;i++){D g=0,ri=0;int a=i?path[i-1]:-1,b=i<n?path[i]:-1;if(a>=0&&b>=0)g-=S[a][b],ri-=R[a][b];if(a>=0)g+=S[a][h],ri+=R[a][h];if(b>=0)g+=S[e][b],ri+=R[e][b];g-=S[e][h];ri-=R[e][h];D val=g*iq-.002*ri-(D(pl)*T[i]+D(ol)*Qq[i]+ci)/B;if(val>bv)bv=val,bi=i,br=r;}}
    vector<int>ins;for(int k=0;k<m;k++)ins.push_back(l[(br+k)%m]);path.insert(path.begin()+bi,ins.begin(),ins.end());}
   D f=F(path);int w=viol(path);D d=pt(f)-pt(fa);dl.push_back(d);if(!w){legal++;best=max(best,d);if(d>1e-9)good++;}if(cy.size()<=400&&det.size()<900){char b[80];sprintf(b," %d/%d:%+.3f%s",(int)cy.size(),nl,d,w?w<100000?("w"+to_string(w)).c_str():"p":"");det+=b;}}
  printf("%zu(%.3f)<-%zu(%.3f): cycles %d single-path %d legal %d better %d best legal %+.3f |%s\n",x,pt(fa),y,pt(F(Bp)),nc,ham,legal,good,best,det.c_str());}
}
