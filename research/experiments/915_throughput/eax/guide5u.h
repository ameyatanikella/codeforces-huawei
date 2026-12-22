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
static vector<char> UNI; // allowed links, all if empty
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
 void setBeta(double b){beta=b;memset(W,0,sizeof W);const float c=beta*.01,d=-.002*beta/unit;for(int i=0;i<N;i++){alignas(32) float x[512];for(int j=0;j<512;j++)x[j]=-80;for(int j=0;j<N;j++)x[j]=c*float(sv(i,j))+d*float(rv(i,j))-b;for(int j=0;j<N;j+=8)*(Z*)(W[i]+j)=vex(*(Z*)(x+j));for(int j=N;j<512;j++)W[i][j]=0;W[i][i]=0;if(!UNI.empty())for(int j=0;j<N;j++)if(!UNI[i*N+j])W[i][j]=0;}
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
