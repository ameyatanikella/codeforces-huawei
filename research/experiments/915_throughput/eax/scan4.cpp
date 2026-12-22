// New engine: remove an agent, score every gap for it and every agent for the hole it leaves with full vector scans, follow the hole.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;typedef unsigned long long ull;
typedef float VF __attribute__((vector_size(32)));typedef int VI __attribute__((vector_size(32)));
const int X=512;
static int N,D,NV;static ll L0,BB,QQ,base_;
static int O[X],PI_[X],S[X][X],R[X][X],Lw[X],Rw[X];static vector<int> bef[X],aft[X];
alignas(32) static float W[X][X],WT[X][X],RO[X],LR[X],V[X],A[X],fP[X],fO[X],PH[X],lk[X],cu[X],cd[X],lkp[X],rnk[X];
static double invB,q;
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
struct Rng{ull s;ull next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}int below(int n){return (unsigned)(((next()>>32)*(ull)n)>>32);}double u(){return (next()>>11)*0x1p-53;}} rng;
static double now(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static double value(ll G,ll E,ll C){return log((QQ+G)*.001)-C*invB-2e-6*E;}
static int a[X+8],pos[X],PO[X+8],PP[X+8],pen[X+8];static ll G,E,C;static int viol;static double pr;
static float gum[8192+X];
static void tables(){q=1/((QQ+G)*.001);for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){float w=(i<N&&j<N&&i!=j)?S[i][j]*.001*q-2e-6*R[i][j]:(i==j&&i<N?-1.f:0.f);W[i][j]=w;WT[j][i]=w;}
 for(int i=0;i<=N;i++)for(int j=N+1;j<X;j++)W[i][j]=WT[i][j]=-1;for(int i=0;i<=N;i++)W[i][N]=i<N?0:-1,WT[i][N]=i<N?0:-1;}
static int mult[X];
static inline int over(int v,int k){return mult[v]*max(0,max(Lw[v]-k,k-Rw[v]));}
static void cum(int l){ // shift charges
 for(int k=l;k<=N;k++){int v=a[k];cu[k+1]=cu[k]+(over(v,k+1)-pen[k]);cd[k+1]=cd[k]+(over(v,k-1)-pen[k]);}}
static void agent(int k){int v=a[k],x=a[k-1],y=a[k+1];RO[v]=-W[x][v]-W[v][y];LR[v]=x==D&&y==D?0:W[x][y];}
static void refresh(int l,int r){ // positions [l,r] have new occupants
 for(int k=l;k<=r;k++){int v=a[k];pos[v]=k;PO[k+1]=PO[k]+O[v];PP[k+1]=PP[k]+PI_[v];pen[k]=over(v,k);PH[v]=fP[v]*PO[k]-fO[v]*PP[k];}
 for(int k=max(1,l-1);k<=min(N,r+1);k++)agent(k);
 for(int k=max(1,l);k<=min(N+1,r+1);k++)lk[k]=(k==1||k==N+1)?0.f:W[a[k-1]][a[k]];
 cum(1);
}
static double capv;
static double holeValue(int u){ // best single fill and close of the hole left by u
 int k=pos[u],x=a[k-1],y=a[k+1];const VF*w=(VF*)W[x],*t=(VF*)WT[y],*ro=(VF*)RO,*lr=(VF*)LR,*p=(VF*)fP,*o=(VF*)fO,*ph=(VF*)PH;
 const float c1=PO[k],c2=PP[k];VF m=(VF){}-1.f;
 for(int i=0;i<NV;i++){VF v=w[i]+t[i]+ro[i]+lr[i]-(p[i]*c1-o[i]*c2-ph[i]);m=v>m?v:m;}
 float b=-1;for(int i=0;i<8;i++)b=max(b,m[i]);return b;
}
static vector<int> feasible(){
 vector<int> L(Lw,Lw+N),Rr(Rw,Rw+N),deg(N),o;for(int x=0;x<N;x++)deg[x]=bef[x].size();
 for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
 for(size_t i=0;i<o.size();i++)for(int y:aft[o[i]]){L[y]=max(L[y],L[o[i]]+1);if(!--deg[y])o.push_back(y);}
 for(int i=N-1;i>=0;i--)for(int y:aft[o[i]])Rr[o[i]]=min(Rr[o[i]],Rr[y]-1);
 for(int x=0;x<N;x++)deg[x]=bef[x].size();vector<char> used(N);vector<int> r;
 for(int k=1;k<=N;k++){int b=-1;for(int x=0;x<N;x++)if(!used[x]&&!deg[x]&&L[x]<=k&&(b<0||Rr[x]<Rr[b]))b=x;if(b<0){fprintf(stderr,"no start\n");exit(1);}used[b]=1;r.push_back(b);for(int y:aft[b])deg[y]--;}
 return r;
}
static int rep[X+8];static ll st[16];
// exact change of a compound move: block [p,p+l) to gap g, holes h[1..k] refilled by f[1..k], last hole closed
static int nb[X+8];
struct Exact{int lo,hi;ll dC,dG,dE;int dv;double d;};
static bool exact(int p,int l,int g,const int*hole,const int*fil,int k,Exact&z){
 // hole[0]=p (block), fil[i] goes to hole[i], hole[i+1]=its old place; hole[k] is closed
 int lo=min(g,p),hi=max(g-1,p+l-1);for(int i=1;i<=k;i++)lo=min(lo,hole[i]),hi=max(hi,hole[i]);
 for(int i=0;i<l;i++)rep[p+i]=-1;for(int i=0;i<k;i++)rep[hole[i]]=fil[i]+1;if(k)rep[hole[k]]=-1;
 int m=lo;for(int s=lo;s<=hi+1;s++){if(s==g)for(int i=0;i<l;i++)nb[m++]=a[p+i];if(s>hi)break;if(!rep[s])nb[m++]=a[s];else if(rep[s]>0)nb[m++]=rep[s]-1;}
 for(int i=0;i<l;i++)rep[p+i]=0;for(int i=0;i<=k;i++)rep[hole[i]]=0;
 if(m!=hi+1){fprintf(stderr,"length %d %d g%d p%d l%d k%d\n",m,hi+1,g,p,l,k);exit(2);}
 nb[lo-1]=a[lo-1];nb[hi+1]=a[hi+1];ll c=0,co=0,t=PO[lo];int dv=0,dG=0,dE=0;
 for(int s=lo;s<=hi;s++){int v=nb[s];c+=t*PI_[v];t+=O[v];dv+=over(v,s)-pen[s];co+=(ll)PO[s]*PI_[a[s]];}
 for(int s=lo;s<=hi+1;s++)if(nb[s]!=a[s]||nb[s-1]!=a[s-1]){int x=nb[s-1],y=nb[s];if(x!=D&&y!=D)dG+=S[x][y],dE+=R[x][y];x=a[s-1];y=a[s];if(x!=D&&y!=D)dG-=S[x][y],dE-=R[x][y];}
 z.lo=lo;z.hi=hi;z.dC=c-co;z.dv=dv;z.dG=dG;z.dE=dE;z.d=log(1+dG*.001*q)-2e-6*dE-z.dC*invB-pr*dv;return true;
}
static int nps[X];
static bool order(const Exact&z,int p,int l,const int*fil,int k){
 for(int s=z.lo;s<=z.hi;s++)nps[nb[s]]=s;
 auto at=[&](int v){int s=pos[v];return s>=z.lo&&s<=z.hi?nps[v]:s;};
 auto ok=[&](int v){int s=nps[v];for(int y:aft[v])if(at(y)<s)return false;for(int y:bef[v])if(at(y)>s)return false;return true;};
 for(int i=0;i<l;i++)if(!ok(a[p+i]))return false;for(int i=0;i<k;i++)if(!ok(fil[i]))return false;return true;
}
int main(){
 if(scanf("%d %lld %lld",&N,&L0,&BB)!=3)return 1;D=N;invB=1./BB;NV=(N+1+7)/8;
 for(int i=0;i<N;i++){double q;int o,p,po;scanf("%lf %d %d %d",&q,&o,&p,&po);QQ+=llround(q*1000);O[i]=o;PI_[i]=p;base_+=(ll)p*L0+(ll)po*o;fP[i]=p*invB;fO[i]=o*invB;}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);S[i][j]=lround(v*1000);}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);R[i][j]=lround(v*1000);}
 int M;scanf("%d",&M);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);aft[a-1].push_back(b-1);bef[b-1].push_back(a-1);}
 for(int i=0;i<N;i++)scanf("%d %d",Lw+i,Rw+i);
 rng.s=opt("SEED",1)*7919+88172645463325252ull;for(int i=0;i<20;i++)rng.next();for(float&x:gum)x=-log(-log(rng.u()+1e-12))-.577;
 double TL=opt("TL",2);ll IT=opt("IT",0);double upper=QQ*.001+100.*(N-1);int DM=opt("DEPTH",6);
 vector<int> s0=feasible();a[0]=a[N+1]=D;for(int i=0;i<N;i++)a[i+1]=s0[i];
 for(int k=1;k<=N;k++){if(k<N)G+=S[a[k]][a[k+1]],E+=R[a[k]][a[k+1]];}
 G+=30000ll*N;tables();G-=30000ll*N; // the scale of a good route
 for(int i=0;i<N;i++)mult[i]=4;
 const double link=100*q;for(int i=N;i<X;i++)RO[i]=LR[i]=V[i]=A[i]=-1;
 PO[1]=PP[1]=0;refresh(1,N);C=base_;for(int k=1;k<=N;k++)C+=(ll)PO[k]*PI_[a[k]],viol+=pen[k];
 const double NZ=opt("NOISE",1);const int REF=opt("REF",8);const double NF=opt("NF",NZ);double ctl=1;int fs=0,ns=0;double T0=opt("T0",.3)*link,T1=opt("T1",.05)*link,P0=opt("P0",.3)*link,P1=opt("P1",2)*link,T=T0;pr=P0;double CR=opt("CR",1.5),VR=opt("VR",.5);int B2=opt("B2",20);
 int adj=0;double nextp=0;ll acc=0,it=0,ex=0,scans=0,dep[16]={},pas[16]={};double t0=now(),bestF=-1e9;static int bestA[X];double f=0;ll lastacc=-100;
 static float gv[X+16],hv[X];static int lock[X],stamp=0;
 auto values=[&]{for(int v=0;v<N;v++)V[v]=holeValue(v);for(int v=0;v<N;v++)A[v]=RO[v]+max(LR[v],(float)(V[v]-VR*T));};
 for(;;it++){
  if(!(it&255)){f=IT?double(it)/IT:(now()-t0)/TL;if(f>=1)break;T=T0*pow(T1/T0,f);pr=ctl*P0*pow(P1/P0,f)*.25;ns++;fs+=!viol;if(ns==32){ctl=min(4.,max(.04,ctl*exp(.1*(.18*32-fs)/5.76)));ns=fs=0;if(++adj%8==0){for(int k=1;k<=N;k++){int&m=mult[a[k]];m=min(20,max(4,m+(pen[k]?2:-1)));}viol=0;for(int k=1;k<=N;k++)viol+=pen[k]=over(a[k],k);cum(1);}if(getenv("VERB")&&f>=nextp&&(nextp+=.06))fprintf(stderr,"%.2f T %.3f P %.3f viol %d acc %lldk F %.4f best %.4f\n",f,T/link,pr*4/link,viol,acc/1000,100*exp(value(G,E,C))/upper,100*exp(bestF)/upper);}if(!(it&65535))tables(),refresh(1,N);if(acc>lastacc+REF||!(it&4095))lastacc=acc,values();}
  int l=1;unsigned z=rng.next()>>40;if((z&127)<(unsigned)B2)l=2+(z>>7)%3;
  int p=1+rng.below(N+1-l),u=a[p],w=a[p+l-1],Lx=a[p-1],Rx=a[p+l];
  const double e=-T*log(rng.u()+1e-300);
  float bo=0,bp=0,rem=0;int cp=0,gl=1,gr=N+1;
  for(int i=0;i<l;i++){int v=a[p+i];bo+=fO[v];bp+=fP[v];cp+=pen[p+i];gl=max(gl,Lw[v]-i-2);gr=min(gr,Rw[v]-i+3);for(int y:bef[v]){int s=pos[y];if(s<p)gl=max(gl,s+1);}for(int y:aft[v]){int s=pos[y];if(s>=p+l)gr=min(gr,s);}}
  if(gl>gr)continue;
  rem=-lk[p]-lk[p+l]+pr*cp;const float ph=bp*PO[p]-bo*PP[p];
  // every gap for the block
  const float*wi=WT[u],*wo=W[w];const float*no=gum+(rng.next()&8191);float bg=-1e9;int g=-1;const float Tn=T*NZ,Tf=T*NF;
  for(int s=gl;s<=gr;s++)gv[s]=wi[a[s-1]]+wo[a[s]]-lk[s]-(bp*PO[s]-bo*PP[s]-ph);
  for(int s=gl;s<=gr;s++){if(s>=p&&s<=p+l)continue;float v=gv[s]+Tn*no[s];
   int at=s<=p?s:s-l;float c=0;if(at<Lw[u])c=Lw[u]-at;else if(at+l-1>Rw[w])c=at+l-1-Rw[w];v-=pr*mult[u]*c;if(v>bg)bg=v,g=s;}
  if(g<0)continue;
  double cur=rem+bg;stamp++;int hole[16],fil[16],k=0;hole[0]=p;for(int i=0;i<l;i++)lock[a[p+i]]=stamp;lock[a[g-1]]=lock[a[g]]=stamp;lock[Lx]=lock[Rx]=stamp;
  int h=p,x=Lx,y=Rx;bool done=false;
  auto shift=[&](int hh){return pr*l*(hh>=g?cu[hh]-cu[g]:cd[g]-cd[hh+1]);};
  auto attempt=[&](double est)->bool{ // exact test and installation
   Exact z;ex++;exact(p,l,g,hole,fil,k,z);if(z.d<-e)return false;if(C+z.dC>BB&&z.dC>0)return false;if(!order(z,p,l,fil,k))return false;
   for(int s=z.lo;s<=z.hi;s++)a[s]=nb[s];G+=z.dG;E+=z.dE;C+=z.dC;viol+=z.dv;refresh(z.lo,z.hi);acc++;pas[k]++;
   if(!viol&&C<=BB){double F=value(G,E,C);if(F>bestF)bestF=F,memcpy(bestA,a+1,sizeof(int)*N);}
   return true;
  };
  if(cur+W[x][y]*(x!=D||y!=D)-shift(h)>=-e&&attempt(0))continue;
  for(int d=0;d<DM;d++){
   scans++;dep[d]++;
   const float c1=PO[h],c2=PP[h],thr=-e-cur-CR*T*(d==0?1:1);const float*wx=W[x],*wy=WT[y];VF*o=(VF*)hv;
   {const VF*w=(VF*)wx,*t=(VF*)wy,*A1=(VF*)A,*p1=(VF*)fP,*o1=(VF*)fO,*h1=(VF*)PH;for(int i=0;i<NV;i++)o[i]=w[i]+t[i]+A1[i]-(p1[i]*c1-o1[i]*c2-h1[i]);}
   int bu=-1,cu_=-1;float bv=-1e9,cv=-e-cur;const float*nf=gum+(rng.next()&8191);
   for(int v=0;v<N;v++)if(hv[v]>thr&&lock[v]!=stamp){
    int c=over(v,h)-pen[pos[v]];float fv=hv[v]-pr*c;if(fv<=thr&&fv<=cv)continue;
    bool ok=true;int s=pos[v];for(int y:aft[v])if(pos[y]<h){ok=false;break;}if(ok)for(int y:bef[v])if(pos[y]>h){ok=false;break;}if(!ok)continue;
    float open=fv-A[v]+RO[v],clo=open+LR[v]-shift(s);
    if(clo>cv)cv=clo,cu_=v;fv+=Tf*nf[v];if(fv>bv)bv=fv,bu=v;
   }
   if(cu_>=0){fil[k]=cu_;hole[k+1]=pos[cu_];k++;if(attempt(0)){done=true;break;}k--;}
   if(bu<0||d+1==DM)break;
   {int v=bu,s=pos[v];float open=wx[v]+wy[v]+RO[v]-(fP[v]*c1-fO[v]*c2-PH[v])-pr*(over(v,h)-pen[s]);cur+=open;fil[k]=v;hole[++k]=s;lock[v]=stamp;h=s;x=a[s-1];y=a[s+1];if(lock[x]==stamp&&x!=D&&false)break;lock[x]=lock[y]=stamp;}
  }
 }
 double el=now()-t0;
 fprintf(stderr,"%lldk tries %.2fs (%.0f ns), scans %.2f, exact %.3f, accepted %.2f%% (%lldk) by length",it/1000,el,el*1e9/it,double(scans)/it,double(ex)/it,100.*acc/it,acc/1000);for(int i=0;i<=DM;i++)fprintf(stderr," %.0f%%",100.*pas[i]/max(1ll,acc));fprintf(stderr,", viol %d, points %.4f\n",viol,100*exp(bestF)/upper);
 for(int i=0;i<N;i++)printf("%d ",bestA[i]+1);puts("");
}
