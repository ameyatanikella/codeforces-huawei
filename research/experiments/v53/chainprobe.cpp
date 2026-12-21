// Probe: chain-slot reassignment. Cut the route at its weakest links into chains, pick k
// non-adjacent chains (no precedence between them), and reassign them to each other's places
// by max-weight assignment: gain/risk against the fixed neighbours of the place, plus cost
// linearised at the current order. Rebuild, check validity exactly, accept if F improves.
// usage: chainprobe INSTANCE OUTPUT ITERS [KMAX] [CUTQ] [SEED]
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;
int n;long long I,B;vector<double>q;vector<long long>L,pi,po;double Q=0;
vector<double>S,Rk;vector<int>lo,hi;vector<vector<int>>pred,succ;vector<uint64_t>anc;int W;
bool comp(int a,int b){return (anc[(size_t)a*W+b/64]>>(b&63)&1)||(anc[(size_t)b*W+a/64]>>(a&63)&1);}
struct Eval{double F,G;long long C;bool ok;};
Eval eval(const vector<int>&p){long long ctx=I,C=0;double G=0,R=0;vector<int>pos(n);bool ok=true;
 for(int k=0;k<n;k++){int a=p[k];pos[a]=k;if(k<lo[a]||k>hi[a])ok=false;C+=pi[a]*ctx+po[a]*L[a];ctx+=L[a];if(k+1<n){G+=S[a*n+p[k+1]];R+=Rk[a*n+p[k+1]];}}
 for(int a=0;a<n&&ok;a++)for(int b:succ[a])if(pos[a]>=pos[b]){ok=false;break;}
 return {log(Q+G)-(double)C/B-.002*R,G,C,ok&&C<=B};}
vector<int> hung(int k,const vector<double>&w){const double INF=1e18;vector<double>U(k+1),V(k+1),mn(k+1);vector<int>P(k+1),way(k+1);vector<char>used(k+1);
 for(int i=1;i<=k;i++){P[0]=i;int j0=0;fill(mn.begin(),mn.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=P[j0],j1=0;double d=INF;
   for(int j=1;j<=k;j++)if(!used[j]){double c=-w[(i0-1)*k+j-1]-U[i0]-V[j];if(c<mn[j])mn[j]=c,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}
   for(int j=0;j<=k;j++)if(used[j])U[P[j]]+=d,V[j]-=d;else mn[j]-=d;j0=j1;}while(P[j0]);
  do{int j1=way[j0];P[j0]=P[j1];j0=j1;}while(j0);}
 vector<int>col(k);for(int j=1;j<=k;j++)col[P[j]-1]=j-1;return col;}
int main(int c,char**v){
 ifstream in(v[1]),out(v[2]);int iters=atoi(v[3]),KMAX=c>4?atoi(v[4]):40;double cutq=c>5?atof(v[5]):.3;uint64_t rs=c>6?atoll(v[6]):1;
 in>>n>>I>>B;q.resize(n);L.resize(n);pi.resize(n);po.resize(n);
 for(int i=0;i<n;i++){in>>q[i]>>L[i]>>pi[i]>>po[i];Q+=q[i];}
 S.resize((size_t)n*n);Rk.resize((size_t)n*n);for(auto&x:S)in>>x;for(auto&x:Rk)in>>x;
 int m;in>>m;pred.assign(n,{});succ.assign(n,{});for(int e=0;e<m;e++){int a,b;in>>a>>b;a--;b--;succ[a].push_back(b);pred[b].push_back(a);}
 lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){in>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 W=(n+63)/64;anc.assign((size_t)n*W,0);
 {vector<int>indeg(n),ord;for(int u=0;u<n;u++)for(int x:succ[u])indeg[x]++;for(int u=0;u<n;u++)if(!indeg[u])ord.push_back(u);
  for(size_t i=0;i<ord.size();i++)for(int x:succ[ord[i]])if(--indeg[x]==0)ord.push_back(x);
  for(int x:ord)for(int u:pred[x]){anc[(size_t)x*W+u/64]|=1ULL<<(u&63);for(int w=0;w<W;w++)anc[(size_t)x*W+w]|=anc[(size_t)u*W+w];}}
 vector<int>p(n);for(int k=0;k<n;k++){out>>p[k];p[k]--;}
 Eval cur=eval(p);double F0=cur.F;
 uint64_t r=rs*0x9E3779B97F4A7C15ULL+1;auto rnd=[&](){r^=r<<13;r^=r>>7;r^=r<<17;return r;};
 int acc=0,tried=0,same=0,bad=0,inval=0;
 for(int it=0;it<iters;it++){
  double s=1/(Q+cur.G),cw=1.0/B;
  // link values and cuts at the weakest links (randomised threshold)
  vector<double>lv(n-1);for(int k=0;k+1<n;k++)lv[k]=s*S[p[k]*n+p[k+1]]-.002*Rk[p[k]*n+p[k+1]];
  vector<double>srt=lv;double qq=cutq*(0.5+(rnd()%1000)/1000.0);nth_element(srt.begin(),srt.begin()+int(qq*(n-2)),srt.end());double th=srt[int(qq*(n-2))];
  vector<int>st={0};for(int k=0;k+1<n;k++)if(lv[k]<=th||(rnd()%16==0))st.push_back(k+1);
  int nc=st.size();st.push_back(n);if(nc<6)continue;
  // pick non-adjacent chains, mutually unordered
  int K=4+rnd()%(KMAX-3);vector<int>ids(nc);iota(ids.begin(),ids.end(),0);
  int a0=0,a1=nc;if(rnd()&1){int span=min(nc,K*(2+(int)(rnd()%5)));a0=rnd()%(nc-span+1);a1=a0+span;}
  vector<int>cand(ids.begin()+a0,ids.begin()+a1);for(int i=(int)cand.size()-1;i>0;i--)swap(cand[i],cand[rnd()%(i+1)]);
  vector<char>tk(nc,0);vector<int>sel;
  for(int ci:cand){if((int)sel.size()>=K)break;if((ci>0&&tk[ci-1])||(ci+1<nc&&tk[ci+1]))continue;bool ok=true;
   for(int x=st[ci];x<st[ci+1]&&ok;x++)for(int cj:sel)for(int y=st[cj];y<st[cj+1]&&ok;y++)if(comp(p[x],p[y]))ok=false;
   if(!ok)continue;tk[ci]=1;sel.push_back(ci);}
  sort(sel.begin(),sel.end());int k=sel.size();if(k<3)continue;
  // linearised cost: for a place j (start position), tokens before and price after, using current order
  vector<double>Ob(n+1,0),Pa(n+1,0);for(int x=0;x<n;x++)Ob[x+1]=Ob[x]+L[p[x]];for(int x=n-1;x>=0;x--)Pa[x]=Pa[x+1]+pi[p[x]];
  vector<double>w((size_t)k*k,-1e9);
  for(int x=0;x<k;x++){int cx=sel[x];int f=p[st[cx]],l=p[st[cx+1]-1];double o=0,pp=0;for(int z=st[cx];z<st[cx+1];z++){o+=L[p[z]];pp+=pi[p[z]];}
   for(int y=0;y<k;y++){int cy=sel[y];int a=st[cy],b=st[cy+1];int pv=a?p[a-1]:-1,nx=b<n?p[b]:-1;
    // window check at the place's start (lengths may differ; exact check later)
    bool ok=true;for(int z=st[cx];z<st[cx+1]&&ok;z++){int pz=a+(z-st[cx]);if(pz<lo[p[z]]||pz>hi[p[z]])ok=false;}if(!ok)continue;
    double val=0;if(pv>=0)val+=s*S[pv*n+f]-.002*Rk[pv*n+f];if(nx>=0)val+=s*S[l*n+nx]-.002*Rk[l*n+nx];
    double ob=Ob[a]-(cx<cy?o:0),pa=Pa[b]-(cx>cy?pp:0);val-=cw*(pp*ob+o*pa);w[x*k+y]=val;}}
  vector<int>col=hung(k,w);bool bd=false,sm=true;for(int x=0;x<k;x++){if(w[x*k+col[x]]<-1e8)bd=true;if(col[x]!=x)sm=false;}
  if(bd){bad++;continue;}if(sm){same++;continue;}
  vector<int>who(k);for(int x=0;x<k;x++)who[col[x]]=sel[x];
  vector<int>np;np.reserve(n);int y=0;for(int ci=0;ci<nc;ci++){int src=tk[ci]?who[y++]:ci;for(int z=st[src];z<st[src+1];z++)np.push_back(p[z]);}
  tried++;Eval e=eval(np);if(!e.ok){inval++;continue;}if(e.F<=cur.F+1e-12)continue;p=np;cur=e;acc++;}
 const char*nm=v[1];for(const char*z=v[1];*z;z++)if(*z=='/')nm=z+1;
 printf("%-16s F0=%.5f dF=%+.6f acc=%d tried=%d same=%d bad=%d invalid=%d\n",nm,F0,cur.F-F0,acc,tried,same,bad,inval);
}
