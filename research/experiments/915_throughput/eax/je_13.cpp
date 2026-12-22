#include <bits/stdc++.h>
#include <x86intrin.h>
#pragma GCC optimize("O3,fast-math")
#pragma GCC target("avx2,fma,bmi,bmi2,lzcnt,popcnt")
using namespace std;typedef long long ll;
static int N;static ll L0,Bud,QQ;static vector<ll> O,PIN;static vector<int> lo,hi;static vector<vector<int>> succ,pred_;static double INV_B,extra=0;static vector<vector<int>> S_,R_;
static inline double sv(int a,int b){return S_[a][b]*.001;}static inline double rv(int a,int b){return R_[a][b]*.001;}
static unsigned long long LP_[8],lt;typedef double M_;
#define LAP(i) {auto t_=__rdtsc();LP_[i]+=t_-lt;lt=t_;}
static double elapsed(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
// Priced path model, compact tables (row stride KS), all loops over slots vectorised. Same mathematics as guide3.h.
typedef float Z __attribute__((vector_size(32)));typedef int I8 __attribute__((vector_size(32)));typedef unsigned long long U;
#define FI static inline __attribute__((always_inline))
FI Z vex(Z x){x=x>80.f?Z{}+80.f:x;x=x<-80.f?Z{}-80.f:x;Z t=x*1.44269504f;I8 n=__builtin_convertvector(t+200.5f,I8)-200;Z r=(t-__builtin_convertvector(n,Z))*.693147181f;return (Z)((n+127)<<23)*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}
FI Z vlg(Z x){I8 i=(I8)x;Z m=(Z)((i&0x7fffff)|0x3f800000),t=(m-1)/(m+1),q=t*t;return __builtin_convertvector((i>>23)-127,Z)*.693147181f+2*t*(1+q*(.33333333f+q*(.2f+q*.142857f)));}
FI float hs(Z s){return s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];}
FI float hm(Z s){float x=s[0];for(int i=1;i<8;i++)x=max(x,s[i]);return x;}
FI Z sum8(const Z*s){
#ifdef __AVX2__
 Z a=__builtin_ia32_haddps256(__builtin_ia32_haddps256(s[0],s[1]),__builtin_ia32_haddps256(s[2],s[3])),b=__builtin_ia32_haddps256(__builtin_ia32_haddps256(s[4],s[5]),__builtin_ia32_haddps256(s[6],s[7]));
 return __builtin_ia32_vperm2f128_ps256(a,b,0x20)+__builtin_ia32_vperm2f128_ps256(a,b,0x31);
#else
 Z r;for(int i=0;i<8;i++)r[i]=hs(s[i]);return r;
#endif
}
FI void pick(float*o,const float*t,const int*ix,int n){ // o[i]=t[ix[i]]
#ifdef __AVX2__
 for(int i=0;i<n;i+=8)*(Z*)(o+i)=__builtin_ia32_gathersiv8sf(Z{},t,*(const I8*)(ix+i),(Z)(I8{}-1),4);
#else
 for(int i=0;i<n;i++)o[i]=t[ix[i]];
#endif
}
struct Guide{
 float CLIP=50;
 static constexpr int E=511; // the empty agent
 alignas(32) float W[512][512],V[512][512],start_[512],es[512],el[512],vis[512],M[512*520];
 float *al,*be,*g,*base,*tm;vector<float> store;int KS=0,K=0;
 alignas(32) int ra[512],ca[512];
 double lam[505],lam0[505],beta=10,unit=1,want[505],cen[505],T[506],Q[506],mu=1,ztop=0,t0=0;int evals=0,slot[505],k0=-1;
 vector<int> in[506],out[506];struct Pair{int a,b;vector<float> f,h;};vector<Pair> pr;
 vector<float> mar,msl;int off[506]; // per-agent rows: marginals and summed message logs
 void curves(const int*p){T[0]=0;for(int k=0;k<N;k++)T[k+1]=T[k]+O[p[k]];Q[N]=0;for(int k=N;k--;)Q[k]=Q[k+1]+PIN[p[k]];}
 void setBeta(double b){beta=b;memset(W,0,sizeof W);const float c=beta*.01,d=-.002*beta/unit;for(int i=0;i<N;i++){alignas(32) float x[512];for(int j=0;j<512;j++)x[j]=-80;for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b;for(int j=0;j<N;j+=8)*(Z*)(W[i]+j)=vex(*(Z*)(x+j));for(int j=N;j<512;j++)W[i][j]=0;W[i][i]=0;}
  for(int i=0;i<512;i++)for(int j=0;j<512;j++)V[j][i]=W[i][j];nh=0;}
 void rescale(double invQG){double u=100*invQG;for(int j=0;j<N;j++)lam[j]*=unit/u;unit=u;}
 void start(double invQG){
  unit=100*invQG;for(int k=0;k<=N;k++)in[k].clear(),out[k].clear();for(int j=0;j<N;j++)in[lo[j]].push_back(j),out[hi[j]+1].push_back(j);
  vector<int> fr;K=0;for(int k=0;k<N;k++){for(int j:out[k])fr.push_back(slot[j]);for(int j:in[k]){if(fr.empty())slot[j]=K++;else slot[j]=fr.back(),fr.pop_back();}}
  K=(K+7)/8*8;KS=K%256?K:K+8;size_t z=size_t(KS)*(N+1);store.assign(5*z+16,0);float*p=store.data();p+=(-(size_t)p/4)&7;al=p;be=al+z;g=be+z;base=g+z;tm=base+z;
  off[0]=0;for(int j=0;j<N;j++)off[j+1]=off[j]+(hi[j]-lo[j]+8)/8*8;mar.assign(off[N]+8,0);msl=mar;
  pr.clear();for(int a=0;a<N;a++)for(int b:succ[a])if(hi[a]>=lo[b])pr.push_back({a,b,vector<float>((hi[a]-lo[a]+8)/8*8,1),vector<float>((hi[b]-lo[b]+8)/8*8,1)});fill_n(lam,N,0.);fill_n(want,N,1.);k0=-1;
 }
 float at(int k,int j)const{return al[k*KS+slot[j]]*be[k*KS+slot[j]];}
 void nodes(){ // node weights relative to the best agent of each position, so that big cost differences do not underflow
  const double u=mu*INV_B/unit;static double pt[508],pq[508];pt[0]=pq[0]=0;for(int k=0;k<N;k++)pt[k+1]=pt[k]+T[k],pq[k+1]=pq[k]+Q[k+1];
  fill(msl.begin(),msl.end(),0.f);auto add=[&](int j,const vector<float>&v){float*x=&msl[off[j]];for(size_t i=0;i<v.size();i+=8){Z a;memcpy(&a,&v[i],32);a=vlg(a);Z b;memcpy(&b,x+i,32);b+=a;memcpy(x+i,&b,32);}};for(auto&e:pr)add(e.a,e.f),add(e.b,e.h);
  for(int j=0;j<N;j++){int l=lo[j],h=hi[j]+1;cen[j]=u*(PIN[j]*(pt[h]-pt[l])+O[j]*(pq[h]-pq[l]))/(h-l);lam0[j]=lam[j];const float*x=&msl[off[j]];float*y=tm+slot[j];for(int k=l;k<h;k++)y[k*KS]=x[k-l];}
  alignas(32) float a0[512],a1[512],a2[512];fill_n(a0,512,-1e30f);fill_n(a1,512,0.f);fill_n(a2,512,0.f);ztop=0;
  for(int k=0;k<N;k++){for(int j:out[k])a0[slot[j]]=-1e30f,a1[slot[j]]=a2[slot[j]]=0;for(int j:in[k])if(want[j]>1e-3)a0[slot[j]]=beta*(cen[j]+lam[j]),a1[slot[j]]=beta*u*PIN[j],a2[slot[j]]=beta*u*O[j];
   if(k<=k0)continue;const float t=T[k],q=Q[k+1];Z x=Z{}-1e30f,*b=(Z*)(base+k*KS),*m=(Z*)(tm+k*KS);
   for(int i=0;i<K/8;i++){Z w=((Z*)a0)[i]-((Z*)a1)[i]*t-((Z*)a2)[i]*q+m[i];b[i]=w;x=w>x?w:x;}float c=hm(x);ztop+=c;for(int i=0;i<K/8;i++){Z y=b[i]-c;b[i]=vex(y<-CLIP?Z{}-CLIP:y);}}
 }
 void row(int r){pick(M+r*KS,V[ra[r]],ca,K);}
 void col(int c){alignas(32) float t[512];pick(t,W[ca[c]],ra,K);for(int r=0;r<K;r++)M[r*KS+c]=t[r];}
 double eval(const double*l,double*gr){
  ++evals;double z=ztop;const int n=K/8,s0=max(k0,0);
  for(int j=0;j<N;j+=8){Z x;for(int i=0;i<8;i++)x[i]=j+i<N?float(beta*(l[j+i]-lam0[j+i])):0.f;*(Z*)(el+j)=vex(x);}
  memset(es,0,sizeof es);fill_n(ra,512,E);fill_n(ca,512,E);
  for(int j=0;j<N;j++)if(lo[j]<=s0&&hi[j]>=s0)es[slot[j]]=el[j],ra[slot[j]]=ca[slot[j]]=j;
  for(int r=0;r<K;r++)row(r);
  for(int k=s0;k<N;k++){
   Z*A=(Z*)(al+k*KS),*G=(Z*)(g+k*KS),*b=(Z*)(base+k*KS),*e=(Z*)es,s{};
   if(k>s0||k0<0){if(k>s0)for(int j:in[k])es[slot[j]]=el[j];for(int i=0;i<n;i++)G[i]=b[i]*e[i];}
   if(k==s0){for(int i=0;i<n;i++)s+=A[i]=k0<0?G[i]:((Z*)start_)[i];}
   else{
    for(int j:out[k])if(ra[slot[j]]==j)ra[slot[j]]=E,memset(M+slot[j]*KS,0,K*4);
    for(int j:in[k])ra[slot[j]]=j,row(slot[j]);
    const Z*P=(Z*)(al+(k-1)*KS);
    for(int r=0;r<K;r+=8){Z v[8]={};const float*m=M+r*KS;for(int i=0;i<n;i++,m+=8){Z p=P[i];v[0]+=*(Z*)m*p;v[1]+=*(Z*)(m+KS)*p;v[2]+=*(Z*)(m+2*KS)*p;v[3]+=*(Z*)(m+3*KS)*p;v[4]+=*(Z*)(m+4*KS)*p;v[5]+=*(Z*)(m+5*KS)*p;v[6]+=*(Z*)(m+6*KS)*p;v[7]+=*(Z*)(m+7*KS)*p;}
     s+=A[r/8]=sum8(v)*G[r/8];}
    for(int j:out[k])if(ca[slot[j]]==j)ca[slot[j]]=E,col(slot[j]);
    for(int j:in[k])ca[slot[j]]=j,col(slot[j]);
   }
   float t=hs(s);z+=log(t);t=1/t;for(int i=0;i<n;i++)A[i]*=t;
  }
  for(int c=0;c<K;c++)be[(N-1)*KS+c]=ra[c]!=E;
  for(int k=N-1;k>s0;k--){
   for(int j:in[k])if(ca[slot[j]]==j)ca[slot[j]]=E,col(slot[j]);
   for(int j:out[k])ca[slot[j]]=j,col(slot[j]);
   alignas(32) float buf[512];Z*A=(Z*)(be+(k-1)*KS),*x=(Z*)(be+k*KS),*G=(Z*)(g+k*KS),*y=(Z*)buf,s{};for(int i=0;i<n;i++)y[i]=x[i]*G[i],A[i]=Z{};
   for(int r=0;r<K;r+=8){Z b=y[r/8];if(hs(b)==0)continue;Z c[8];for(int q=0;q<8;q++)c[q]=Z{}+b[q];const float*m=M+r*KS;for(int i=0;i<n;i++,m+=8)A[i]+=*(Z*)m*c[0]+*(Z*)(m+KS)*c[1]+*(Z*)(m+2*KS)*c[2]+*(Z*)(m+3*KS)*c[3]+*(Z*)(m+4*KS)*c[4]+*(Z*)(m+5*KS)*c[5]+*(Z*)(m+6*KS)*c[6]+*(Z*)(m+7*KS)*c[7];}
   for(int i=0;i<n;i++)s+=A[i];float t=1/hs(s);for(int i=0;i<n;i++)A[i]*=t;
   for(int j:in[k])if(ra[slot[j]]==j)ra[slot[j]]=E,memset(M+slot[j]*KS,0,K*4);
   for(int j:out[k])ra[slot[j]]=j,row(slot[j]);
  }
  memset(vis,0,sizeof vis);for(int j=0;j<N;j++)gr[j]=want[j]>1e-3?-want[j]:0,z-=beta*(want[j]>1e-3?want[j]*l[j]:0);
  for(int k=s0;k<=N;k++){if(k>s0)for(int j:out[k])gr[j]+=vis[slot[j]],vis[slot[j]]=0;if(k==N)break;
   Z*A=(Z*)(al+k*KS),*b=(Z*)(be+k*KS),*v=(Z*)vis,s{};for(int i=0;i<n;i++)s+=A[i]*b[i];float t=1/hs(s);for(int i=0;i<n;i++)b[i]*=t;if(k>k0)for(int i=0;i<n;i++)v[i]+=A[i]*b[i];}
  return z/beta;
 }
 static constexpr int H=12;double sH[H][505],yH[H][505],rH[H];int nh=0;
 double solve(int steps,double tol){
  double gr[505],d[505],l2[505],g2[505],f=eval(lam,gr),err=0;auto dot=[&](const double*a,const double*b){double s=0;for(int j=0;j<N;j++)s+=a[j]*b[j];return s;};
  for(int it=0;;it++){
   err=0;for(int j=0;j<N;j++)err+=fabs(gr[j]);if(err<tol||it>=steps)break;
   double aa[H];int m=min(nh,H);copy_n(gr,N,d);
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
 void messages(float damp){static float c[520],d[520]; // chance that the partner stands on the right side, without this pair's own message
  for(int j=0;j<N;j++){float*x=&mar[off[j]];const float*a=al+slot[j],*b=be+slot[j];for(int k=lo[j];k<=hi[j];k++)x[k-lo[j]]=k>k0?a[k*KS]*b[k*KS]:0;}
  for(auto&e:pr){const int a=e.a,b=e.b;if(want[b]<=1e-3)continue;const int la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];const float da=1-want[a];
   if(want[a]<=1e-3){fill(e.h.begin(),e.h.end(),1.f);continue;}
   float t=0,u=0,q=da,v=da;const float*ma=&mar[off[a]],*mb=&mar[off[b]];
   for(int k=0;k<=hb-lb;k++)t+=c[k]=mb[k]/e.h[k];for(int k=0;k<=ha-la;k++)q+=d[k]=ma[k]/e.f[k];
   const float ti=t>1e-9f?1/t:0,qi=q>1e-9f?1/q:0;
   for(int k=max(ha,hb);k>=la;k--){if(k<=ha){float&f=e.f[k-la];f+=((ti>0?max(1e-4f,u*ti):1.f)-f)*damp;}if(k>=lb&&k<=hb)u+=c[k-lb];}
   for(int k=min(la,lb);k<=hb;k++){if(k>=lb){float&f=e.h[k-lb];f+=((qi>0?max(1e-4f,v*qi):1.f)-f)*damp;}if(k>=la&&k<=ha)v+=d[k-la];}}
 }
 void meanCurves(double damp){static double o[505],p[505];alignas(32) float a1[512]={},a2[512]={};
  for(int k=0;k<N;k++){for(int j:out[k])a1[slot[j]]=a2[slot[j]]=0;for(int j:in[k])a1[slot[j]]=PIN[j],a2[slot[j]]=O[j];o[k]=p[k]=0;if(k<=k0)continue;
   Z x{},y{},*A=(Z*)(al+k*KS),*B=(Z*)(be+k*KS);for(int i=0;i<K/8;i++){Z w=A[i]*B[i];x+=w*((Z*)a1)[i];y+=w*((Z*)a2)[i];}p[k]=hs(x);o[k]=hs(y);}
  double t=k0<0?0:t0;for(int k=k0+1;k<=N;k++){T[k]+=(t-T[k])*damp;if(k<N)t+=o[k];}t=0;for(int k=N-1;k>k0;k--){t+=p[k];Q[k]+=(t-Q[k])*damp;}}
 double sweep(int R,int steps,double tol,float damp){double e=0;for(int r=0;r<=R;r++){nodes();e=solve(steps,tol);if(r<R)messages(damp),meanCurves(.8);}return e;}
};
#ifndef LAP
#define LAP(i)
#endif
// Beam over prefixes, scored by the priced path model. Candidates come from lists sorted per last agent.
struct Beam{
 template<int WN>struct St{U b[WN];float v,tok,price;int last;};
 static constexpr float NO=-1e30f;
 FI int sign8(I8 c){
#ifdef __AVX2__
  return __builtin_ia32_movmskps256((Z)c);
#else
  int m=0;for(int i=0;i<8;i++)m|=int(unsigned(c[i])>>31)<<i;return m;
#endif
 }
 alignas(32) float nt[512],Oc[512],BT[64][256],LS[513*520];int LK=0;unsigned char P8[256][8];
 const float*LP[513];vector<float> lists;float mb[513];
 vector<vector<unsigned>> hist;vector<float> cs,base;vector<unsigned> ci,tab,hk;vector<float> sk,smp;vector<array<float,1>> dum;
 double occ=.8;float eps=1e-4,wbe=1,wlam=1;ll made=0,tried=0,dups=0,cands=0,batches=0;double best=-1,bestG=0;vector<int> route,freeRoute;double freeBest=-1;
 double stop=0,rs=0,rw=1e-9;int resolveEvery=80,RR=1,RS=5;double RQ=0;vector<char> due;double RT=3,soft=.3,damp=.6;vector<float> ly_,ln_;alignas(32) float L1[512][512],L2[512][512];
 void init(){
#ifdef __AVX2__
  __builtin_ia32_ldmxcsr(0x9fc0); // tiny numbers count as zero: they are very slow otherwise
#endif
  for(int m=0;m<256;m++){int n=0;for(int i=0;i<8;i++)if(m>>i&1)P8[m][n++]=i;for(;n<8;)P8[m][n++]=0;}}
 void occupancy(const Guide&G,int from){ // logs of the chance that an agent is still to come / already done, from position k on (by position and slot)
  const int KS=G.KS;ly_.resize(size_t(KS)*(N+2)+8);ln_.resize(ly_.size());static float y[520],z[520];
  for(int j=0;j<N;j++){int l=max(lo[j],from-1),h=hi[j]+1;if(l>=h)continue;float s=0;int n=0;for(int k=h;k>l;k--){if(k<h)s+=G.at(k,j);float q=min(1.f,max(0.f,s));y[n]=max(q,eps);z[n++]=max(1-q,eps);}
   for(int i=0;i<n;i+=8){Z a;memcpy(&a,y+i,32);a=vlg(a)*float(occ);memcpy(y+i,&a,32);memcpy(&a,z+i,32);a=vlg(a)*float(occ);memcpy(z+i,&a,32);}
   for(int i=0;i<n;i++)ly_[(h-i)*KS+G.slot[j]]=y[i],ln_[(h-i)*KS+G.slot[j]]=z[i];}
 }
 template<int WN>void run(Guide&G,int W){
  const int K=G.K,n8=K/8,n32=(n8+3)/4*4;LK=G.KS;const float cc=G.beta*INV_B/G.unit*G.mu;hist.assign(N,{});if(W>9999){for(auto*v:{&cs,&sk,&smp})v->reserve(10*W);for(auto*v:{&ci,&hk})v->reserve(10*W);}occupancy(G,0);
  {const float c=G.beta*.01,d=-.002*G.beta/G.unit;for(int i=0;i<N;i++)for(int j=0;j<N;j++)L2[j][i]=L1[i][j]=c*float(sv(i,j))+d*float(rv(i,j))-float(G.beta);}
  static vector<St<WN>> cur,nx;if(W>9999)for(auto*v:{&cur,&nx})v->reserve(5*W);cur.assign(1,St<WN>{});float price=0;for(int j=0;j<N;j++)price+=PIN[j];cur[0].price=price;cur[0].last=K;
  alignas(32) int ag[520],ca[520];fill_n(ag,520,Guide::E);fill_n(ca,520,Guide::E);double loss=.2,depth=30;float offs=0;for(int i=0;i<512;i++)L1[Guide::E][i]=L2[Guide::E][i]=0;fill_n(LS+K*LK,K,0.f);
  double t0=stop>0?elapsed():0,spent=0;ll made0=made;
  due.assign(N+1,0);if(resolveEvery)for(int k=0,l=N;k+2<N;k++)if(RQ>0?(N-1-k<=RQ*l&&l-(N-1-k)>=5)||l-(N-1-k)>=resolveEvery:(k+1)%resolveEvery==0)due[k]=1,l=N-1-k;
  static U pm[512][WN];U H[WN];bool pc[512];struct MQ{float sc;unsigned id;};vector<MQ> mq;
  for(int k=0;k<N;k++){
   for(int j:G.out[k])if(ag[G.slot[j]]==j)ag[G.slot[j]]=Guide::E;
   for(int j:G.in[k]){int r=G.slot[j];ag[r]=j;alignas(32) float t[512];pick(t,L2[j],ca,K);for(int c=0;c<K;c++)LS[c*LK+r]=t[c];}
   for(int w=0;w<WN;w++)H[w]=0;for(int j:G.out[k+1])H[G.slot[j]>>6]|=1ull<<(G.slot[j]&63);
   const float Ts=G.T[k+1];const size_t n=cur.size();float pbar=0;{int c=0;for(size_t q=0;q<n;q+=1+n/64)pbar+=cur[q].price,c++;pbar/=c;}
   if(stop>0&&k>40&&!(k&7)&&made>made0){ // width follows the clock
    double now=elapsed(),each=(now-t0-spent)/(made-made0),left=stop-now;for(int i=k;i<N;i++)if(due[i])left-=rs/rw*(N-i-1);W=min(45000.,max(3000.,left/(N-k)/max(each,1e-9)));}
   LAP(0) // per slot terms
   float open=0,maxO=0,dl[512];const float*be=G.be+k*G.KS,*ly=&ly_[(k+1)*G.KS],*ln=&ln_[(k+1)*G.KS];
   for(int r=0;r<K;r++){int j=ag[r];pc[r]=false;if(j==Guide::E){nt[r]=NO;Oc[r]=dl[r]=0;continue;}
    float w=ly[r]-wlam*float(G.beta*(G.lam[j]+G.cen[j]));dl[r]=ln[r]-w;open+=w;Oc[r]=cc*O[j];maxO=max(maxO,Oc[r]);
    nt[r]=wbe*(be[r]>0?log(be[r]+1e-30f):-69.f)+dl[r]-cc*(PIN[j]*Ts-float(O[j])*PIN[j]+O[j]*pbar);
    for(int w=0;w<WN;w++)pm[r][w]=0;for(int p:pred_[j])if(hi[p]>=k){if(lo[p]<k)pm[r][G.slot[p]>>6]|=1ull<<(G.slot[p]&63),pc[r]=true;else nt[r]=NO;}}
   for(int g=0;g<n32;g++){float*t=BT[g];t[0]=0;for(int m=1;m<256;m++){int l=__builtin_ctz(m);t[m]=t[m&(m-1)]+(g*8+l<K?dl[g*8+l]:0);}}
   LAP(1) // value of each state before the next agent is chosen
   base.resize(n);fill_n(mb,K+1,NO);mq.clear();tried+=n;
   for(size_t q=0;q<n;q++){const St<WN>&s=cur[q];const unsigned char*y=(const unsigned char*)s.b;float a=0,b=0,c=0,d=0;
    for(int g=0;g<n32;g+=4)a+=BT[g][y[g]],b+=BT[g+1][y[g+1]],c+=BT[g+2][y[g+2]],d+=BT[g+3][y[g+3]];
    float x=s.v+open+((a+b)+(c+d))-cc*(s.tok-Ts)*s.price,dp=pbar-s.price;U m=0;for(int w=0;w<WN;w++)m|=H[w]&~s.b[w];
    if(__builtin_expect(m!=0,0)){int cnt=0,r=0;for(int w=0;w<WN;w++){U z=H[w]&~s.b[w];if(z)cnt+=__builtin_popcountll(z),r=w*64+__builtin_ctzll(z);}
     base[q]=NO;if(cnt==1)mq.push_back({x+nt[r]+LS[s.last*LK+r]+dp*Oc[r],unsigned(q<<9|r)});continue;}
    base[q]=x;x+=max(0.f,dp*maxO);if(x>mb[s.last])mb[s.last]=x;}
   LAP(2) // sorted successor lists, down to the depth that can matter
   float top=NO,mk[513];for(int c=0;c<=K;c++){if(mb[c]<=NO)continue;Z x=Z{}+NO;const Z*l=(const Z*)(LS+c*LK),*nz=(const Z*)nt;for(int i=0;i<n8;i++){Z y=l[i]+nz[i];x=y>x?y:x;}mk[c]=hm(x);top=max(top,mb[c]+mk[c]);}for(auto&x:mq)top=max(top,x.sc);
   const double want=W/(1-loss);size_t step=max<size_t>(1,n/min<size_t>(2000,max<size_t>(200,W/16)));float tau=-1e20f;if(top<=-1e25f){best=-1;return;}
   auto expand=[&](size_t q,float th,float*os,unsigned*oi)__attribute__((always_inline)){const St<WN>&s=cur[q];const float bs=base[q],dp=pbar-s.price,tp=bs+max(0.f,dp*maxO);const float*p=LP[s.last];int o=0;
     for(;tp+p[0]>th;p+=24){Z sc=bs+*(const Z*)p+dp*((const Z*)p)[1];I8 sl=((const I8*)p)[2],wd,ix=sl>>5;
      if(WN<=4){typedef int V8 __attribute__((vector_size(32),aligned(8)));I8 bb=*(const V8*)s.b;wd=__builtin_shuffle(bb,ix);}else for(int i=0;i<8;i++)wd[i]=((const int*)s.b)[ix[i]];
      int m=sign8((I8)(sc>th))&~sign8(wd<<(31-(sl&31)));typedef unsigned char B8 __attribute__((vector_size(8)));B8 pb;memcpy(&pb,P8[m],8);I8 pv=__builtin_convertvector(pb,I8);
      Z a=__builtin_shuffle(sc,pv);I8 b=__builtin_shuffle(sl|int(q<<9),pv);memcpy(os+o,&a,32);memcpy(oi+o,&b,32);o+=__builtin_popcount(m);}
     return o;};
   for(int att=0;;att++,depth*=2){
    const float loose=n*20<want||att>4?-1e20f:top-depth;lists.resize(size_t(K+1)*(K+16)*3+64);float*lp=lists.data();lp+=(-(size_t)lp/4)&7;
    for(int c=0;c<=K;c++){LP[c]=lp;if(mb[c]>NO){const float cut=loose-mb[c];struct E2{float k;int r;}e[520];int m=0;const Z*l=(const Z*)(LS+c*LK),*nz=(const Z*)nt;
      if(mk[c]>cut)for(int i=0;i<n8;i++){Z y=l[i]+nz[i];for(int z=sign8((I8)(y>max(cut,-1e25f)));z;z&=z-1){int r=__builtin_ctz(z);e[m++]={y[r],i*8+r};}}
      if(m>24)sort(e,e+m,[](const E2&a,const E2&b){return a.k>b.k;});else for(int a=1;a<m;a++){E2 x=e[a];int b=a;for(;b&&e[b-1].k<x.k;b--)e[b]=e[b-1];e[b]=x;}
      for(int a=0;a<m;a+=8,lp+=24)for(int i=0;i<8;i++){bool u=a+i<m;lp[i]=u?e[a+i].k:NO;lp[8+i]=u?Oc[e[a+i].r]:0;((int*)lp)[16+i]=u?e[a+i].r:0;}}
     for(int i=0;i<8;i++)lp[i]=NO,lp[8+i]=0,((int*)lp)[16+i]=0;lp+=24;}
    if(n*20<want){depth=60;break;}
    // threshold from a sample of the states
    smp.clear();static float os[1024];static unsigned oi[1024];for(size_t q=step/2;q<n;q+=step){if(base[q]<=NO)continue;int m=expand(q,loose,os,oi);for(int i=0;i<m;i++)smp.push_back(os[i]);}
    for(size_t q=step/2;q<mq.size();q+=step)if(mq[q].sc>loose)smp.push_back(mq[q].sc);
    size_t rk=want/step;if(smp.size()>rk+1){nth_element(smp.begin(),smp.begin()+rk,smp.end(),greater<float>());tau=smp[rk];depth=max(4.,1.3*(top-tau)+1);break;}
    if(loose<=-1e19f){depth=60;break;}
   }
   LAP(3)
   const size_t cap=2*size_t(want)+64*(K+16)+1024;if(cs.size()<cap)cs.resize(cap),ci.resize(cap);size_t nc=0;
   auto shrink=[&](size_t to){smp.assign(cs.begin(),cs.begin()+nc);nth_element(smp.begin(),smp.begin()+to,smp.end(),greater<float>());tau=smp[to];size_t m=0;for(size_t c=0;c<nc;c++){cs[m]=cs[c];ci[m]=ci[c];m+=cs[c]>tau;}nc=m;};
   for(size_t q=0;q<n;q++){if(base[q]>NO)nc+=expand(q,tau,&cs[nc],&ci[nc]);if(nc>2*size_t(want)+256)shrink(want);}
   for(auto&x:mq)if(x.sc>tau){cs[nc]=x.sc;ci[nc++]=x.id;if(nc>2*size_t(want)+256)shrink(want);}
   if(nc>1.25*want+64)shrink(want);cands+=nc;
   LAP(4)
   if(!nc){best=-1;return;}
   // children, one per (visited set, last agent)
   int lg=8;while((1u<<lg)<nc*2)lg++;tab.assign(1u<<lg,0);nx.resize(nc);hk.resize(nc);sk.resize(nc);unsigned m=0;const float off=offs;float mx=NO;
   for(size_t c=0;c<nc;c++){const unsigned id=ci[c],r=id&511;const St<WN>&s=cur[id>>9];const int j=ag[r];
    if(pc[r]){U z=0;for(int w=0;w<WN;w++)z|=pm[r][w]&~s.b[w];if(z)continue;}
    St<WN>&t=nx[m];for(int w=0;w<WN;w++)t.b[w]=(s.b[w]|(r>>6==unsigned(w)?1ull<<(r&63):0))&~H[w];
    static const U mu_[8]={0x9E3779B97F4A7C15ull,0xC2B2AE3D27D4EB4Full,0x165667B19E3779F9ull,0xD6E8FEB86659FD93ull,0xA0761D6478BD642Full,0xE7037ED1A0B428DBull,0x8EBC6AF09C88C6E3ull,0x589965CC75374CC3ull};
    U h=r*0xFF51AFD7ED558CCDull;for(int w=0;w<WN;w++)h+=t.b[w]*mu_[w]^h>>29;h^=h>>32;h*=0xD6E8FEB86659FD93ull;unsigned x=h>>(64-lg),tg=h&255;
    const float v=s.v+LS[s.last*LK+r]-cc*PIN[j]*s.tok-off;int at=-1;
    for(;tab[x];x=(x+1)&((1u<<lg)-1)){if((tab[x]&255)!=tg)continue;unsigned i=(tab[x]>>8)-1;const St<WN>&o=nx[i];bool e=o.last==int(r);for(int w=0;w<WN;w++)e&=o.b[w]==t.b[w];if(e){at=i;break;}}
    if(at>=0){dups++;if(v>nx[at].v)nx[at].v=v,sk[at]=cs[c],hk[at]=(id>>9)<<9|j,mx=max(mx,v);continue;}
    t.v=v;t.tok=s.tok+O[j];t.price=s.price-PIN[j];t.last=r;hk[m]=(id>>9)<<9|j;sk[m]=cs[c];mx=max(mx,v);tab[x]=++m<<8|tg;}
   LAP(5)
   if(!m){best=-1;return;}
   loss=.7*loss+.3*min(.75,1-double(m)/nc);if(m>1.1*W+64){ // fewer duplicates than expected: back to the best W
    smp.assign(sk.begin(),sk.begin()+m);nth_element(smp.begin(),smp.begin()+W,smp.end(),greater<float>());float c=smp[W];unsigned o=0;for(unsigned i=0;i<m;i++)if(sk[i]>c)nx[o]=nx[i],hk[o++]=hk[i];m=o;}
   made+=m;nx.resize(m);hist[k].assign(hk.begin(),hk.begin()+m);offs=mx;cur.swap(nx);
   for(int j:G.out[k])if(ca[G.slot[j]]==j)ca[G.slot[j]]=Guide::E;
   for(int j:G.in[k]){int c=G.slot[j];ca[c]=j;pick(LS+c*LK,L1[j],ag,K);}
   if(due[k]){LAP(0) double a=elapsed();resolve<WN>(G,k,cur);a=elapsed()-a;spent+=a;rs+=a;rw+=N-k-1;LAP(6)}
  }
  finish<WN>(cur);
 }
 template<int WN>void resolve(Guide&G,int k,vector<St<WN>>&cur){ // re-price the rest of the route for the present beam
  const int K=G.K;const float cc=G.beta*INV_B/G.unit*G.mu,Ts=G.T[k+1];const float*ly=&ly_[(k+1)*G.KS],*ln=&ln_[(k+1)*G.KS],*be=G.be+k*G.KS;static float dl[512];int who[512];fill_n(who,512,-1);for(int j=0;j<N;j++)if(lo[j]<=k&&hi[j]>k)who[G.slot[j]]=j;
  for(int r=0;r<K;r++)dl[r]=who[r]<0?0:ln[r]-ly[r]+wlam*float(G.beta*(G.lam[who[r]]+G.cen[who[r]]));
  vector<float> sc(cur.size());float top=NO;for(size_t q=0;q<cur.size();q++){auto&s=cur[q];float x=s.v-cc*(s.tok-Ts)*s.price+wbe*log(be[s.last]+1e-30f);for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)x+=dl[e*64+__builtin_ctzll(b)];sc[q]=x;top=max(top,x);}
  double tot=0;static float vis[512];memset(vis,0,sizeof vis);memset(G.start_,0,sizeof G.start_);G.t0=0;
  for(size_t q=0;q<cur.size();q++){double w=soft*(sc[q]-top);if(w<-12)continue;w=exp(w);auto&s=cur[q];tot+=w;G.start_[s.last]+=w;G.t0+=w*s.tok;for(int e=0;e<WN;e++)for(U b=s.b[e];b;b&=b-1)vis[e*64+__builtin_ctzll(b)]+=w;}
  for(int r=0;r<K;r++)G.start_[r]/=tot;G.t0/=tot;fill_n(G.want,N,1.);for(int j=0;j<N;j++)if(hi[j]<=k)G.want[j]=0;else if(lo[j]<=k)G.want[j]=max(0.,1-vis[G.slot[j]]/tot);
  G.k0=k;G.nh=0;double dt=G.t0-G.T[k+1];for(int m=k+1;m<=N;m++)G.T[m]+=dt*double(N-m)/(N-k-1.);
  G.sweep(RR,RS,RT,damp);occupancy(G,k+1);
 }
 template<int WN>void finish(vector<St<WN>>&cur){ // exact score of the most promising final states
  vector<int> id(cur.size());for(size_t i=0;i<id.size();i++)id[i]=i;int kp=min<int>(id.size(),60);nth_element(id.begin(),id.begin()+kp-1,id.end(),[&](int a,int b){return cur[a].v>cur[b].v;});best=freeBest=-1;
  for(int q=0;q<kp;q++){vector<int> r(N);unsigned c=id[q];for(int k=N;k--;){unsigned x=hist[k][c];r[k]=x&511;c=x>>9;}
   double g=0,e=0,t=L0,co=extra;for(int k=0;k<N;k++){if(k)g+=sv(r[k-1],r[k]),e+=rv(r[k-1],r[k]);co+=t*PIN[r[k]];t+=O[r[k]];}
   double f=(QQ*.001+g)/(QQ*.001+100.*(N-1))*100*exp(-co*INV_B-.002*e);if(f>freeBest)freeBest=f,freeRoute=r,bestG=g;if(co<=Bud&&f>best)best=f,route=r;}
 }
 void go(Guide&G,int W){G.K<=128?run<2>(G,W):G.K<=256?run<4>(G,W):run<8>(G,W);}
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
 double seed;if(scanf("%lf",&seed)!=1)return 1;double wide=13.*.1;
 istringstream f(synth(wide));f>>N>>L0>>Bud;O.resize(N);PIN=O;lo.resize(N);hi=lo;succ.resize(N);pred_.resize(N);INV_B=1./Bud;
 for(int i=0;i<N;i++){double q;ll o,p,po;f>>q>>o>>p>>po;QQ+=llround(q*1000);O[i]=o;PIN[i]=p;extra+=double(po)*o;}
 S_.assign(N,vector<int>(N));R_=S_;for(auto*m:{&S_,&R_})for(auto&r:*m)for(int&x:r){double d;f>>d;x=lround(d*1000);}
 int M;f>>M;for(int i=0;i<M;i++){int a,b;f>>a>>b;succ[a-1].push_back(b-1);pred_[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){f>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=pred_[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:succ[o[i]]){lo[y]=max(lo[y],lo[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:succ[o[i]])hi[o[i]]=min(hi[o[i]],hi[y]-1);}
 vector<int> p(N);iota(p.begin(),p.end(),0);stable_sort(p.begin(),p.end(),[&](int a,int b){return lo[a]+hi[a]<lo[b]+hi[b];});
 static Guide G;static Beam B;B.init();double bt=20;B.occ=.8;B.resolveEvery=80;
 int ws[]={100,3000};int pass=0;
 for(int W:ws){double t0=ms();unsigned long long c0=__rdtsc();if(!pass){G.start(1/(QQ*.001+88.*(N-1)));G.curves(p.data());}else{G.curves(B.freeRoute.data());G.k0=-1;fill_n(G.want,N,1.);G.rescale(1/(QQ*.001+B.bestG));}
  int e0=G.evals;G.setBeta(bt);G.sweep(pass?3:6,12,8,.6);int e1=G.evals;double t1=ms();unsigned long long c1=__rdtsc();
  ll m0=B.made,r0=B.tried,q0=B.cands;memset(LP_,0,sizeof LP_);lt=__rdtsc();B.go(G,W);double t2=ms();unsigned long long c2=__rdtsc();
  printf("cyc per state: setup %.0f slot %.0f base %.0f lists %.0f scan %.0f child %.0f resolve %.0f cands per state %.2f\n",LP_[0]/M_(B.made-m0),LP_[1]/M_(B.made-m0),LP_[2]/M_(B.made-m0),LP_[3]/M_(B.made-m0),LP_[4]/M_(B.made-m0),LP_[5]/M_(B.made-m0),LP_[6]/M_(B.made-m0),(B.cands-q0)/M_(B.made-m0));printf("W %d K %d pts %.4f guide %d evals %.1f ms %.0f kcyc per eval | beam %.1f ms made %.2fM tried %.2fM %.0f cyc per state, resolve evals %d\n",W,G.K,B.best,e1-e0,t1-t0,(c1-c0)/1e3/(e1-e0),t2-t1,(B.made-m0)/1e6,(B.tried-r0)/1e6,double(c2-c1)/(B.made-m0+1),G.evals-e1);pass++;}
}
