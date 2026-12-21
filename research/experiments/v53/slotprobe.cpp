// Probe: slot-reassignment LNS on a finished route. Pick k non-adjacent positions whose
// agents are mutually unordered by precedence, take those agents out, and reassign them to
// the same slots by a max-weight assignment. Weight of agent e in slot j: gain/risk against
// the fixed neighbours of j, minus the cost of e there, linearised at the current order.
// Accept if the exact F improves.  usage: slotprobe INSTANCE OUTPUT ITERS [KMAX] [SEED]
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <chrono>
using namespace std;
int n;long long I,B;vector<double>q;vector<long long>L,pi,po;double Q=0;
vector<double>S,Rk;vector<int>lo,hi;vector<vector<int>>pred,succ;vector<uint64_t>anc;int W;
bool comparable(int a,int b){return (anc[(size_t)a*W+b/64]>>(b&63)&1)||(anc[(size_t)b*W+a/64]>>(a&63)&1);}
struct Eval{double F,G,R;long long C;};
Eval eval(const vector<int>&p){long long ctx=I,C=0;double G=0,R=0;
 for(int k=0;k<n;k++){int a=p[k];C+=pi[a]*ctx+po[a]*L[a];ctx+=L[a];if(k+1<n){G+=S[a*n+p[k+1]];R+=Rk[a*n+p[k+1]];}}
 return {log(Q+G)-(double)C/B-.002*R,G,R,C};}
// max-weight assignment on k x k (weights w, -1e18 = forbidden); returns col of each row
vector<int> hung(int k,const vector<double>&w){const double INF=1e18;vector<double>U(k+1),V(k+1),mn(k+1);vector<int>P(k+1),way(k+1);vector<char>used(k+1);
 for(int i=1;i<=k;i++){P[0]=i;int j0=0;fill(mn.begin(),mn.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=P[j0],j1=0;double d=INF;
   for(int j=1;j<=k;j++)if(!used[j]){double c=-w[(i0-1)*k+j-1]-U[i0]-V[j];if(c<mn[j])mn[j]=c,way[j]=j0;if(mn[j]<d)d=mn[j],j1=j;}
   for(int j=0;j<=k;j++)if(used[j])U[P[j]]+=d,V[j]-=d;else mn[j]-=d;j0=j1;}while(P[j0]);
  do{int j1=way[j0];P[j0]=P[j1];j0=j1;}while(j0);}
 vector<int>col(k);for(int j=1;j<=k;j++)col[P[j]-1]=j-1;return col;}
int main(int c,char**v){
 ifstream in(v[1]),out(v[2]);int iters=atoi(v[3]),KMAX=c>4?atoi(v[4]):80;uint64_t rs=c>5?atoll(v[5]):1;
 in>>n>>I>>B;q.resize(n);L.resize(n);pi.resize(n);po.resize(n);
 for(int i=0;i<n;i++){in>>q[i]>>L[i]>>pi[i]>>po[i];Q+=q[i];}
 S.resize((size_t)n*n);Rk.resize((size_t)n*n);for(auto&x:S)in>>x;for(auto&x:Rk)in>>x;
 int m;in>>m;pred.assign(n,{});succ.assign(n,{});for(int e=0;e<m;e++){int a,b;in>>a>>b;a--;b--;succ[a].push_back(b);pred[b].push_back(a);}
 lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){in>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 W=(n+63)/64;anc.assign((size_t)n*W,0);
 {vector<int>indeg(n),ord;for(int u=0;u<n;u++)for(int x:succ[u])indeg[x]++;for(int u=0;u<n;u++)if(!indeg[u])ord.push_back(u);
  for(size_t i=0;i<ord.size();i++)for(int x:succ[ord[i]])if(--indeg[x]==0)ord.push_back(x);
  for(int x:ord)for(int u:pred[x]){anc[(size_t)x*W+u/64]|=1ULL<<(u&63);for(int w=0;w<W;w++)anc[(size_t)x*W+w]|=anc[(size_t)u*W+w];}}
 vector<int>p(n),pos(n);for(int k=0;k<n;k++){out>>p[k];p[k]--;pos[p[k]]=k;}
 Eval cur=eval(p);double F0=cur.F;
 uint64_t r=rs*0x9E3779B97F4A7C15ULL+1;auto rnd=[&](){r^=r<<13;r^=r>>7;r^=r<<17;return r;};
 auto t0=chrono::steady_clock::now();int acc=0,tried=0,nk=0,nbad=0,nsame=0;long ksum=0;
 vector<char>taken(n);vector<int>slots,els;vector<double>w;
 vector<double>fOb(n+1),fPa(n+2),mOb(n+1),mPa(n+2);
 for(int it=0;it<iters;it++){
  // choose slots
  int K=8+rnd()%(KMAX-7);fill(taken.begin(),taken.end(),0);slots.clear();els.clear();
  int a0=0,a1=n;if(rnd()&1){int span=min(n,K*(2+(int)(rnd()%6)));a0=rnd()%(n-span+1);a1=a0+span;}
  vector<int>cand(a1-a0);iota(cand.begin(),cand.end(),a0);
  for(int i=(int)cand.size()-1;i>0;i--)swap(cand[i],cand[rnd()%(i+1)]);
  for(int j:cand){if((int)slots.size()>=K)break;if((j>0&&taken[j-1])||(j+1<n&&taken[j+1]))continue;
   int e=p[j];bool ok=true;for(int x:els)if(comparable(e,x)){ok=false;break;}if(!ok)continue;taken[j]=1;slots.push_back(j);els.push_back(e);}
  sort(slots.begin(),slots.end());int k=slots.size();if(k<3){nk++;continue;}ksum+=k;els.clear();for(int j:slots)els.push_back(p[j]);
  // prefix sums over fixed agents and over moved agents in their current slots
  fOb[0]=0;mOb[0]=0;for(int j=0;j<n;j++){int a=p[j];fOb[j+1]=fOb[j]+(taken[j]?0:L[a]);mOb[j+1]=mOb[j]+(taken[j]?L[a]:0);}
  fPa[n]=0;mPa[n]=0;for(int j=n-1;j>=0;j--){int a=p[j];fPa[j]=fPa[j+1]+(taken[j]?0:pi[a]);mPa[j]=mPa[j+1]+(taken[j]?pi[a]:0);}
  double s=1/(Q+cur.G),cw=1.0/B;w.assign((size_t)k*k,-1e9);
  for(int x=0;x<k;x++){int e=els[x];
   for(int y=0;y<k;y++){int j=slots[y];if(j<lo[e]||j>hi[e])continue;bool ok=true;
    for(int u:pred[e])if(!taken[pos[u]]&&pos[u]>=j){ok=false;break;}if(!ok)continue;
    for(int u:succ[e])if(!taken[pos[u]]&&pos[u]<=j){ok=false;break;}if(!ok)continue;
    int pv=j?p[j-1]:-1,nx=j+1<n?p[j+1]:-1;double val=0;
    if(pv>=0)val+=s*S[pv*n+e]-.002*Rk[pv*n+e];if(nx>=0)val+=s*S[e*n+nx]-.002*Rk[e*n+nx];
    val-=cw*(pi[e]*(fOb[j]+mOb[j])+L[e]*(fPa[j+1]+mPa[j+1]));w[x*k+y]=val;}}
  vector<int>col=hung(k,w);bool bad=false;for(int x=0;x<k;x++)if(w[x*k+col[x]]<-1e8)bad=true;if(bad){nbad++;continue;}
  vector<int>np=p;bool same=true;for(int x=0;x<k;x++){np[slots[col[x]]]=els[x];if(col[x]!=x)same=false;}
  if(same){nsame++;continue;}tried++;
  Eval e2=eval(np);if(e2.C>B||e2.F<=cur.F+1e-12)continue;
  p=np;for(int j=0;j<n;j++)pos[p[j]]=j;cur=e2;acc++;}
 double sec=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 const char*nm=v[1];for(const char*z=v[1];*z;z++)if(*z=='/')nm=z+1;
 fprintf(stderr,"k<3 %d bad %d same %d avgk %.1f\n",nk,nbad,nsame,ksum/max(1.0,double(iters-nk)));printf("%-16s F0=%.5f F=%.5f dF=%+.6f (~%+.3f pts) acc=%d tried=%d %.2fs\n",nm,F0,cur.F,cur.F-F0,(exp(cur.F-F0)-1)*100*exp(F0)/exp(F0)*0+0,acc,tried,sec);
}
