#include <bits/stdc++.h>
#include <x86intrin.h>
#pragma GCC optimize("O3,fast-math")
#pragma GCC target("avx2,fma,bmi,bmi2,lzcnt,popcnt")
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
// Priced path model that can be re-solved for the rest of the route after any prefix.
struct Guide{
 typedef float Z __attribute__((vector_size(32)));
 alignas(32) float M[512][512],g[505][512],al[505][512],be[505][512],base[505][512],start_[512];
 float W[505][512],V[505][512],el[512];
 double lam[505],lam0[505],beta=10,unit=1,want[505],cen[505];int evals=0,slot[505],K=0,ra[512],ca[512],k0=-1;
 vector<int> in[506],out[506];
 struct Pair{int a,b;vector<float> f,h;};vector<Pair> pr;
 double T[506],Q[506];
 static float ex(float x){x=min(80.f,max(x,-80.f));union{float f;int i;}u;float t=x*1.44269504f;int n=int(t+200.f)-200;float r=(t-n)*.693147181f;u.i=(n+127)<<23;return u.f*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}
 void curves(const int*p){T[0]=0;for(int k=0;k<N;k++)T[k+1]=T[k]+O[p[k]];Q[N]=0;for(int k=N;k--;)Q[k]=Q[k+1]+PIN[p[k]];}
 void setBeta(double b){beta=b;float c=beta/unit;for(int i=0;i<N;i++)for(int j=0;j<N;j++)W[i][j]=V[j][i]=i==j?0:ex(c*float(sv(i,j)*(unit*.01)-.002*rv(i,j))-beta);nh=0;}
 void bonus(const vector<int>&r,double b){for(int k=1;k<N;k++){int i=r[k-1],j=r[k];W[i][j]=V[j][i]=ex(beta*float((sv(i,j)*(unit*.01)-.002*rv(i,j))/unit-1+b));}}
 void rescale(double invQG){double u=100*invQG;for(int j=0;j<N;j++)lam[j]*=unit/u;unit=u;}
 void start(double invQG){
  unit=100*invQG;for(int k=0;k<=N;k++)in[k].clear(),out[k].clear();for(int j=0;j<N;j++)in[lo[j]].push_back(j),out[hi[j]+1].push_back(j);
  vector<int> fr;K=0;for(int k=0;k<N;k++){for(int j:out[k])fr.push_back(slot[j]);for(int j:in[k]){if(fr.empty())slot[j]=K++;else slot[j]=fr.back(),fr.pop_back();}}
  K=(K+7)/8*8;pr.clear();for(int a=0;a<N;a++)for(int b:succ[a])if(hi[a]>=lo[b])pr.push_back({a,b,vector<float>(hi[a]-lo[a]+1,1),vector<float>(hi[b]-lo[b]+1,1)});fill_n(lam,N,0.);fill_n(want,N,1.);k0=-1;
 }
 double mu=1;double posCost(int j,int k)const{return mu*(PIN[j]*T[k]+O[j]*Q[k+1])*INV_B/unit;}
 void nodes(){ // log weights of agent j at position k relative to the best agent there, so that big cost differences do not underflow
  static float w[505][512];
  for(int j=0;j<N;j++){double b=0;for(int k=lo[j];k<=hi[j];k++)b+=posCost(j,k);cen[j]=b/(hi[j]-lo[j]+1);for(int k=lo[j];k<=hi[j];k++)w[j][k]=beta*(cen[j]-posCost(j,k)+lam[j]);lam0[j]=lam[j];}
  auto add=[&](int j,const vector<float>&v){float*x=w[j]+lo[j];for(size_t i=0;i<v.size();i++)x[i]+=logf(v[i]);};
  for(auto&e:pr)add(e.a,e.f),add(e.b,e.h);
  memset(base,0,sizeof base);static float top[505];fill_n(top,N,-1e30f);for(int j=0;j<N;j++)if(want[j]>1e-3)for(int k=max(lo[j],k0+1);k<=hi[j];k++)top[k]=max(top[k],w[j][k]);
  for(int j=0;j<N;j++)if(want[j]>1e-3)for(int k=max(lo[j],k0+1);k<=hi[j];k++)base[k][slot[j]]=ex(w[j][k]-top[k]);
  ztop=0;for(int k=k0+1;k<N;k++)ztop+=top[k];
 }
 double ztop=0;
 void row(int r){int b=ra[r];if(b<0){memset(M[r],0,K*4);return;}for(int c=0;c<K;c++)M[r][c]=ca[c]<0?0:V[b][ca[c]];}
 void col(int c){int a=ca[c];for(int r=0;r<K;r++)M[r][c]=a<0||ra[r]<0?0:W[a][ra[r]];}
 double eval(const double*l,double*gr){
  ++evals;double z=ztop;const int n=K/8,s0=max(k0,0);for(int j=0;j<N;j++)el[j]=ex(beta*(l[j]-lam0[j]));
  static float es[512];memset(es,0,sizeof es);fill_n(ra,512,-1);fill_n(ca,512,-1);
  for(int j=0;j<N;j++)if(lo[j]<=s0&&hi[j]>=s0)es[slot[j]]=el[j],ra[slot[j]]=ca[slot[j]]=j;
  for(int r=0;r<K;r++)row(r);
  for(int k=s0;k<N;k++){
   Z*A=(Z*)al[k],*G=(Z*)g[k],*b=(Z*)base[k],*e=(Z*)es;
   if(k>s0||k0<0){if(k>s0)for(int j:in[k])es[slot[j]]=el[j];for(int i=0;i<n;i++)G[i]=b[i]*e[i];}
   if(k==s0){if(k0<0)for(int i=0;i<n;i++)A[i]=G[i];else for(int i=0;i<n;i++)A[i]=((Z*)start_)[i];}
   else{
    for(int j:out[k])if(ra[slot[j]]==j)ra[slot[j]]=-1,row(slot[j]);
    for(int j:in[k])ra[slot[j]]=j,row(slot[j]);
    const Z*P=(Z*)al[k-1];
    for(int r=0;r<K;r+=4){Z s0{},s1{},s2{},s3{};const Z*m0=(Z*)M[r],*m1=(Z*)M[r+1],*m2=(Z*)M[r+2],*m3=(Z*)M[r+3];
     for(int i=0;i<n;i++)s0+=m0[i]*P[i],s1+=m1[i]*P[i],s2+=m2[i]*P[i],s3+=m3[i]*P[i];
     auto h=[](Z s){return s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];};al[k][r]=h(s0);al[k][r+1]=h(s1);al[k][r+2]=h(s2);al[k][r+3]=h(s3);}
    for(int i=0;i<n;i++)A[i]*=G[i];
    for(int j:out[k])if(ca[slot[j]]==j)ca[slot[j]]=-1,col(slot[j]);
    for(int j:in[k])ca[slot[j]]=j,col(slot[j]);
   }
   Z s{};for(int i=0;i<n;i++)s+=A[i];float t=0;for(int i=0;i<8;i++)t+=s[i];z+=log(t);t=1/t;for(int i=0;i<n;i++)A[i]*=t;
  }
  for(int c=0;c<K;c++)be[N-1][c]=ra[c]>=0;
  for(int k=N-1;k>s0;k--){
   for(int j:in[k])if(ca[slot[j]]==j)ca[slot[j]]=-1,col(slot[j]);
   for(int j:out[k])ca[slot[j]]=j,col(slot[j]);
   alignas(32) float buf[512];Z*A=(Z*)be[k-1],*x=(Z*)be[k],*G=(Z*)g[k],*y=(Z*)buf;for(int i=0;i<n;i++)y[i]=x[i]*G[i],A[i]=Z{};
   for(int r=0;r<K;r+=4){const Z*m0=(Z*)M[r],*m1=(Z*)M[r+1],*m2=(Z*)M[r+2],*m3=(Z*)M[r+3];float b0=buf[r],b1=buf[r+1],b2=buf[r+2],b3=buf[r+3];
    for(int i=0;i<n;i++)A[i]+=m0[i]*b0+m1[i]*b1+m2[i]*b2+m3[i]*b3;}
   Z s{};for(int i=0;i<n;i++)s+=A[i];float t=0;for(int i=0;i<8;i++)t+=s[i];t=1/t;for(int i=0;i<n;i++)A[i]*=t;
   for(int j:in[k])if(ra[slot[j]]==j)ra[slot[j]]=-1,row(slot[j]);
   for(int j:out[k])ra[slot[j]]=j,row(slot[j]);
  }
  static float vis[512];memset(vis,0,sizeof vis);
  for(int j=0;j<N;j++)gr[j]=want[j]>1e-3?-want[j]:0,z-=beta*(want[j]>1e-3?want[j]*l[j]:0);
  for(int k=s0;k<=N;k++){if(k>s0)for(int j:out[k])gr[j]+=vis[slot[j]],vis[slot[j]]=0;if(k==N)break;
   Z*A=(Z*)al[k],*b=(Z*)be[k],*v=(Z*)vis,s{};for(int i=0;i<n;i++)s+=A[i]*b[i];float t=0;for(int i=0;i<8;i++)t+=s[i];t=1/t;for(int i=0;i<n;i++)b[i]*=t;if(k>k0)for(int i=0;i<n;i++)v[i]+=A[i]*b[i];}
  return z/beta;
 }
 float at(int k,int j)const{return al[k][slot[j]]*be[k][slot[j]];}
 static constexpr int H=12;double sH[H][505],yH[H][505],rH[H];int nh=0;
 double solve(int steps,double tol){
  double gr[505],d[505],l2[505],g2[505],f=eval(lam,gr),err=0;
  for(int it=0;;it++){
   err=0;for(int j=0;j<N;j++)err+=fabs(gr[j]);if(err<tol||it>=steps)break;
   double aa[H];int m=min(nh,H);copy_n(gr,N,d);auto dot=[&](const double*a,const double*b){double s=0;for(int j=0;j<N;j++)s+=a[j]*b[j];return s;};
   for(int t=1;t<=m;t++){int h=(nh-t)%H;aa[h]=dot(sH[h],d)*rH[h];for(int j=0;j<N;j++)d[j]-=aa[h]*yH[h][j];}
   double c=.5/beta;if(m){int h=(nh-1)%H;c=1/(rH[h]*dot(yH[h],yH[h]));}for(int j=0;j<N;j++)d[j]*=c;
   for(int t=m;t;t--){int h=(nh-t)%H;double b=dot(yH[h],d)*rH[h];for(int j=0;j<N;j++)d[j]+=(aa[h]-b)*sH[h][j];}
   double gd=dot(gr,d),mx=0;for(int j=0;j<N;j++)mx=max(mx,fabs(d[j]));if(gd<=0){if(!nh)break;nh=0;continue;}
   double st=min(1.,10/beta/mx),f2=0;int tr=0;for(;tr<8;tr++,st*=.35){for(int j=0;j<N;j++)l2[j]=lam[j]-st*d[j];f2=eval(l2,g2);if(f2<=f-1e-4*st*gd+1e-6*fabs(f))break;}
   if(tr==8){if(!nh)break;nh=0;continue;}
   int h=nh%H;for(int j=0;j<N;j++)sH[h][j]=l2[j]-lam[j],yH[h][j]=g2[j]-gr[j];double sy=dot(sH[h],yH[h]);if(sy>1e-12)rH[h]=1/sy,nh++;
   copy_n(l2,N,lam);copy_n(g2,N,gr);f=f2;}
  eval(lam,gr);return err;
 }
 void messages(float damp){static float c[512],d[512]; // chance that the partner stands on the right side, without this pair's own message
  for(auto&e:pr){const int a=e.a,b=e.b;if(want[b]<=1e-3)continue;const int la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];const float da=1-want[a];
   if(want[a]<=1e-3){fill(e.h.begin(),e.h.end(),1.f);continue;}
   float t=0,u=0,q=da,v=da;fill(c,c+N,0.f);fill(d,d+N,0.f);
   for(int k=max(lb,k0+1);k<=hb;k++)t+=c[k]=at(k,b)/e.h[k-lb];for(int k=max(la,k0+1);k<=ha;k++)q+=d[k]=at(k,a)/e.f[k-la];
   for(int k=max(ha,hb);k>=la;k--){if(k<=ha){float&f=e.f[k-la];f+=((t>1e-9f?max(1e-4f,u/t):1)-f)*damp;}if(k>=lb&&k<=hb)u+=c[k];}
   for(int k=min(la,lb);k<=hb;k++){if(k>=lb){float&f=e.h[k-lb];f+=((q>1e-9f?max(1e-4f,v/q):1)-f)*damp;}if(k>=la&&k<=ha)v+=d[k];}}
 }
 double t0=0; // tokens before position k0+1 (exact prefix average)
 void meanCurves(double damp){static double o[505],p[505];for(int k=0;k<N;k++)o[k]=p[k]=0;
  for(int j=0;j<N;j++)for(int k=max(lo[j],k0+1);k<=hi[j];k++){float x=at(k,j);o[k]+=x*O[j];p[k]+=x*PIN[j];}
  double t=k0<0?0:t0;for(int k=k0+1;k<=N;k++){T[k]+=(t-T[k])*damp;if(k<N)t+=o[k];}t=0;for(int k=N;k>k0;){k--;if(k<=k0)break;t+=p[k];Q[k]+=(t-Q[k])*damp;}}
 void sweep(int R,int steps,double tol,float damp){for(int r=0;r<=R;r++){nodes();solve(steps,tol);if(r<R)messages(damp),meanCurves(.8);}}
};
// Beam over prefixes scored by the priced path model. States keep only the visited bits of agents whose window is open (by slot).
struct Beam{
 typedef Guide::Z Z;typedef int I8 __attribute__((vector_size(32)));typedef unsigned long long U;
 static constexpr int WM=8;
 template<int WN>struct St{U b[WN];float v,sc;int tok,price;unsigned h;int last;};
 alignas(32) float T8[256][8],LS[512][512],nt[512],Oc[512],ln[512],wt[512];
 vector<vector<unsigned>> hist;vector<float> cs;vector<unsigned> cp;vector<unsigned short> cj;vector<unsigned> tab;
 unsigned zob[505];vector<float> logbe,yv;
 double occ=1;float eps=1e-4;int hor=8;ll made=0,tried=0,dups=0;double best=-1,bestG=0;vector<int> route,freeRoute;double freeBest=-1;
 int resolveEvery=40,RR=1,RS=5;double RT=3,soft=1,damp=.6;
 void init(){for(int m=0;m<256;m++)for(int i=0;i<8;i++)T8[m][i]=m>>i&1?-1e30f:0;U x=88172645463325252ull;for(int j=0;j<N;j++){x^=x<<13;x^=x>>7;x^=x<<17;zob[j]=x>>32;}}
 static inline int mask8(I8 c){
#ifdef __AVX2__
  return __builtin_ia32_movmskps256((__attribute__((vector_size(32))) float)c);
#else
  int m=0;for(int i=0;i<8;i++)m|=(c[i]&1)<<i;return m;
#endif
 }
 vector<vector<float>> ly_,ln_;
 void occupancy(const Guide&G,int from){ // logs of the chance that an agent is still to come / already done, from position k on
  for(int j=0;j<N;j++){float y=0;for(int k=N;k>=from;k--){if(k<N&&k<=hi[j]&&k>=lo[j])y+=G.at(k,j);float q=min(1.f,max(0.f,y));ly_[k][j]=occ*logf(max(q,eps));ln_[k][j]=occ*logf(max(1-q,eps));}}}
 template<int WN>void run(Guide&G,int W,const vector<vector<float>>&lw){ // lw: beta*(link value-1)
  ly_.resize(N+1,vector<float>(N));ln_.resize(N+1,vector<float>(N));occupancy(G,0);
  const int K=G.K,n=K/8;const double cc=G.beta*INV_B/G.unit*G.mu;hist.assign(N,{});
  static vector<St<WN>> cur,nx;cur.assign(1,St<WN>{});nx.clear();cur[0].last=-1;double price=0;for(int j=0;j<N;j++)price+=PIN[j];cur[0].price=price;
  int ag[512],ca[512];fill_n(ag,512,-1);fill_n(ca,512,-1);double dupf=.3,pbar=price;
  vector<array<U,WN>> pm(N);array<U,WN> H,HM[24];int hc[24];
  for(int k=0;k<N;k++){
   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=-1;
   for(int j:G.in[k])ag[G.slot[j]]=j;
   // link table from the agents of the last position to those of this one
   for(int j:G.in[k]){int r=G.slot[j];for(int c=0;c<K;c++)if(ca[c]>=0)LS[c][r]=lw[ca[c]][j];}
   H.fill(0);for(int j=0;j<0;j++);for(int j:G.out[k+1])H[G.slot[j]>>6]|=1ull<<(G.slot[j]&63);
   const int hz=min(hor,N-1-k);for(int d=0;d<hz;d++){HM[d].fill(0);hc[d]=d+2;}
   for(int r=0;r<K;r++)if(int j=ag[r];j>=0){for(int d=max(0,hi[j]-k-1);d<hz;d++)HM[d][r>>6]|=1ull<<(r&63);}
   for(int d=0;d<hz;d++)for(int e=1;e<=d+1&&k+e<N;e++)for(int j:G.in[k+e])if(hi[j]<=k+1+d)hc[d]--;
   bool pc[512];const double Ts=G.T[k+1];double pb=0;{int c=0;for(size_t q=0;q<cur.size();q+=1+cur.size()/64)pb+=cur[q].price,c++;pb/=c;}pbar=pb;
   float open=0;for(int r=0;r<K;r++){int j=ag[r];if(j<0){nt[r]=-1e30f;Oc[r]=ln[r]=wt[r]=0;pc[r]=false;continue;}
    wt[r]=ly_[k+1][j]-G.beta*(G.lam[j]+G.cen[j]);ln[r]=ln_[k+1][j];open+=wt[r];Oc[r]=cc*O[j];
    nt[r]=logf(G.be[k][r]+1e-30f)-wt[r]+ln[r]-cc*(PIN[j]*Ts-double(O[j])*PIN[j]+O[j]*pbar);
    pm[j].fill(0);pc[r]=false;for(int p:pred_[j])if(hi[p]>=k&&lo[p]<k){pm[j][G.slot[p]>>6]|=1ull<<(G.slot[p]&63);pc[r]=true;}else if(hi[p]>=k&&lo[p]>=k)nt[r]=-1e30f;}
   // sum of the done-minus-open terms, by byte
   static float bt[64][256];for(int g=0;g<n;g++){bt[g][0]=0;for(int m=1;m<256;m++){int l=__builtin_ctz(m);bt[g][m]=bt[g][m&(m-1)]+(ag[g*8+l]<0?0:ln[g*8+l]-wt[g*8+l]);}}
   alignas(32) float buf[512];
   auto scan=[&](int from,int step,float tau){cs.clear();cp.clear();cj.clear();const Z tz=Z{}+tau;
    for(size_t q=from;q<cur.size();q+=step){const St<WN>&s=cur[q];tried++;
     int must=-1,cnt=0;for(int w=0;w<WN;w++){U m=H[w]&~s.b[w];if(m){cnt+=__builtin_popcountll(m);must=w*64+__builtin_ctzll(m);}}if(cnt>1)continue;
     bool bad=false;for(int d=0;d<hz;d++){int t=0;for(int w=0;w<WN;w++)t+=__builtin_popcountll(HM[d][w]&~s.b[w]);bad|=t>hc[d];}if(bad)continue;
     const unsigned char*by=(const unsigned char*)s.b;float sh=s.v+open;for(int g=0;g<n;g++)sh+=bt[g][by[g]];
     sh-=cc*(s.tok-Ts)*s.price;const Z bz=Z{}+sh,pz=Z{}+float(s.price-pbar);U hit[WN]={};
     const Z*L=s.last<0?nullptr:(const Z*)LS[s.last],*nz=(const Z*)nt,*oz=(const Z*)Oc;Z*o=(Z*)buf;
     for(int g=0;g<n;g++){Z x=nz[g]-pz*oz[g]+*(const Z*)T8[by[g]];if(L)x+=L[g];x+=bz;o[g]=x;hit[g>>3]|=U(mask8(x>tz))<<((g&7)*8);}
     for(int w=0;w<WN;w++)for(U m=hit[w];m;m&=m-1){int r=w*64+__builtin_ctzll(m);if(must>=0&&r!=must)continue;
      if(pc[r]){const auto&p=pm[ag[r]];U z=0;for(int e=0;e<WN;e++)z|=p[e]&~s.b[e];if(z)continue;}
      cs.push_back(buf[r]);cp.push_back(q);cj.push_back(r);}}};
   float tau=-1e20f;const double want=W/(1-dupf);
   if(cur.size()*20>want){int step=max<int>(1,cur.size()/(want<4000?64:200));scan(step/2,step,-1e20f);size_t rk=min<double>(cs.size()-1.,want/step);if(!cs.empty()&&rk+1<cs.size()){nth_element(cs.begin(),cs.begin()+rk,cs.end(),greater<float>());tau=cs[rk];}}
   scan(0,1,tau);
   if(cs.empty()){if(tau>-1e19f)scan(0,1,-1e20f);if(cs.empty()){best=-1;return;}}
   if(cs.size()>want*1.5+64){static vector<float> t;t=cs;size_t rk=want;nth_element(t.begin(),t.begin()+rk,t.end(),greater<float>());tau=t[rk];}
   // children, one per (visited set, last agent)
   size_t sz=64;while(sz<cs.size()*2)sz*=2;tab.assign(sz,0);nx.clear();auto&hs=hist[k];hs.clear();double voff=0;{size_t b=max_element(cs.begin(),cs.end())-cs.begin();voff=cc*double(PIN[ag[cj[b]]])*cur[cp[b]].tok;}
   int cand=0;for(size_t c=0;c<cs.size();c++){if(cs[c]<tau)continue;cand++;const St<WN>&s=cur[cp[c]];const int r=cj[c],j=ag[r];unsigned h=s.h^zob[j];unsigned key=(h^(zob[j]*0x9E3779B1u));size_t x=(key*0x9E3779B1u)&(sz-1);
     float v=float(s.v+(s.last<0?0.:double(LS[s.last][r]))-cc*double(PIN[j])*s.tok+voff);int at=-1;
     for(;tab[x];x=(x+1)&(sz-1)){auto&y=nx[tab[x]-1];if(y.h==h&&y.last==r){at=tab[x]-1;break;}}
     if(at>=0){dups++;if(v>nx[at].v)nx[at].v=v,nx[at].sc=cs[c],hs[at]=cp[c]<<9|j;continue;}
     St<WN> t=s;t.b[r>>6]|=1ull<<(r&63);for(int w=0;w<WN;w++)t.b[w]&=~H[w];t.v=v;t.sc=cs[c];t.tok+=O[j];t.price-=PIN[j];t.h=h;t.last=r;nx.push_back(t);hs.push_back(cp[c]<<9|j);tab[x]=nx.size();}
   made+=nx.size();dupf=.7*dupf+.3*min(.8,1-double(nx.size())/max(1,cand));
   // keep values small
   float m=nx[0].v;for(auto&s:nx)m=max(m,s.v);for(auto&s:nx)s.v-=m;
   cur.swap(nx);
   for(int j:G.out[k])if(ca[G.slot[j]]==j)ca[G.slot[j]]=-1;
   for(int j:G.in[k]){int c=G.slot[j];ca[c]=j;for(int r=0;r<K;r++)if(ag[r]>=0)LS[c][r]=lw[j][ag[r]];}
   if(resolveEvery&&k+2<N&&(k+1)%resolveEvery==0){ // re-price the rest of the route for the present beam
    float top=-1e30f;for(auto&s:cur)top=max(top,s.sc);double tot=0;static float vis[512];memset(vis,0,sizeof vis);memset(G.start_,0,sizeof G.start_);G.t0=0;
    for(auto&s:cur){double w=soft*(s.sc-top);if(w<-12)continue;w=exp(w);tot+=w;G.start_[s.last]+=w;G.t0+=w*s.tok;for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)vis[e*64+__builtin_ctzll(b)]+=w;}
    for(int r=0;r<K;r++)G.start_[r]/=tot;G.t0/=tot;fill_n(G.want,N,1.);for(int j=0;j<N;j++)if(hi[j]<=k)G.want[j]=0;else if(lo[j]<=k)G.want[j]=max(0.,1-vis[G.slot[j]]/tot);
    G.k0=k;G.nh=0;double dt=G.t0-G.T[k+1];for(int m=k+1;m<=N;m++)G.T[m]+=dt*double(N-m)/(N-k-1.);
    G.sweep(RR,RS,RT,damp);occupancy(G,k+1);
   }
  }
  // exact score of the most promising final states
  vector<int> id(cur.size());iota(id.begin(),id.end(),0);int kp=min<int>(id.size(),60);partial_sort(id.begin(),id.begin()+kp,id.end(),[&](int a,int b){return cur[a].v>cur[b].v;});best=freeBest=-1;
  for(int q=0;q<kp;q++){vector<int> r(N);unsigned c=id[q];for(int k=N;k--;){unsigned x=hist[k][c];r[k]=x&511;c=x>>9;}
   double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
   double f=(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e);if(f>freeBest)freeBest=f,freeRoute=r,bestG=g;if(co<=Bud&&f>best)best=f,route=r;}
 }
 void go(Guide&G,int W,const vector<vector<float>>&lw){if(G.K<=128)run<2>(G,W,lw);else if(G.K<=256)run<4>(G,W,lw);else run<8>(G,W,lw);}
};
static string synth(double wide){
 uint64_t z=77;auto u=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return double(z>>11)/9007199254740992.;};
 int n=497;string t;char q[64];
 vector<int>h(n);for(int i=0;i<n;i++)h[i]=i;
 for(int i=n-1;i>0;i--)swap(h[i],h[int(u()*(i+1))]);
 vector<ll>x(n),y(n),w(n);ll c=0,k=1000;
 for(int i=0;i<n;i++)x[i]=1+u()*3000,y[i]=1+u()*200,w[i]=1+u()*200;
 for(int a:h)c+=y[a]*k+w[a]*x[a],k+=x[a];
 snprintf(q,64,"%d 1000 %lld\n",n,c*2);t+=q;
 for(int i=0;i<n;i++){snprintf(q,64,"%.3f %lld %lld %lld\n",u()*100,x[i],y[i],w[i]);t+=q;}
 for(int i=0;i<n*n;i++){double a=u();snprintf(q,64,"%.3f ",i%(n+1)?a*a*99:0.);t+=q;}
 for(int i=0;i<n*n;i++){snprintf(q,64,"%.3f ",i%(n+1)?u():0.);t+=q;}
 snprintf(q,64,"%d\n",n);t+=q;
 for(int e=0;e<n;e++){int i=u()*n,j=u()*n;if(i==j)j=(i+1)%n;if(i>j)swap(i,j);snprintf(q,64,"%d %d\n",h[i]+1,h[j]+1);t+=q;}
 vector<int>l(n),r(n);
 for(int i=0;i<n;i++)l[h[i]]=max(1.,i+1-pow(u(),1.7)*n*wide),r[h[i]]=min(1.*n,i+1+pow(u(),1.7)*n*wide);
 for(int i=0;i<n;i++){snprintf(q,64,"%d %d\n",l[i],r[i]);t+=q;}
 return t;
}

static double ms(){return chrono::duration<double,milli>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
 double seed;if(scanf("%lf",&seed)!=1)return 1;double wide=.28;
 istringstream f(synth(wide));f>>N>>L0>>Bud;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;ll o,p,po;f>>q>>o>>p>>po;QQ+=llround(q*1000);O[i]=o;PIN[i]=p;extra+=double(po)*o;}
 S_.assign(N,vector<int>(N));R_=S_;for(auto*m:{&S_,&R_})for(auto&r:*m)for(int&x:r){double d;f>>d;x=lround(d*1000);}
 int M;f>>M;for(int i=0;i<M;i++){int a,b;f>>a>>b;succ[a-1].push_back(b-1);pred_[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){f>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 vector<int> p(N);iota(p.begin(),p.end(),0);stable_sort(p.begin(),p.end(),[&](int a,int b){return lo[a]+hi[a]<lo[b]+hi[b];});
 static Guide G;static Beam B;B.init();double bt=20;B.occ=.8;B.hor=8;B.resolveEvery=80;
 int ws[]={100,1000,10000};int pass=0;
 for(int W:ws){double t0=ms();unsigned long long c0=__rdtsc();if(!pass){G.start(1/(QQ*.001+88.*(N-1)));G.curves(p.data());}else{G.curves(B.freeRoute.data());G.k0=-1;fill_n(G.want,N,1.);G.rescale(1/(QQ*.001+B.bestG));}
  int e0=G.evals;G.setBeta(bt);G.sweep(pass?3:6,12,8,.6);int e1=G.evals;double t1=ms();unsigned long long c1=__rdtsc();
  vector<vector<float>> lw(N,vector<float>(N));for(int i=0;i<N;i++)for(int j=0;j<N;j++)lw[i][j]=bt*((sv(i,j)*(G.unit*.01)-.002*rv(i,j))/G.unit-1);
  ll m0=B.made,r0=B.tried;B.go(G,W,lw);double t2=ms();unsigned long long c2=__rdtsc();
  printf("W %d K %d pts %.4f guide %d evals %.1f ms %.0f kcyc per eval | beam %.1f ms made %.2fM tried %.2fM %.0f cyc per state, resolve evals %d\n",W,G.K,B.best,e1-e0,t1-t0,(c1-c0)/1e3/(e1-e0),t2-t1,(B.made-m0)/1e6,(B.tried-r0)/1e6,double(c2-c1)/(B.made-m0+1),G.evals-e1);pass++;}
}
