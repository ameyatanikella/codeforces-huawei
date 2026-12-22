// Kick + local repair + keep or undo, everything scored with full vector scans.
#include <bits/stdc++.h>
#include <libproc.h>
#include <unistd.h>
using namespace std;
typedef long long ll;typedef unsigned long long ull;
typedef float VF __attribute__((vector_size(32)));typedef int VI __attribute__((vector_size(32)));
const int X=512;
static int N,D,NV;static ll L0,BB,QQ,base_;
static int O[X],PI_[X],S[X][X],R[X][X],Lw[X],Rw[X],mult[X];static vector<int> bef[X],aft[X];
alignas(32) static float W[X][X],WT[X][X],RO[X],LR[X],V[X],A[X],fP[X],fO[X],PH[X],lk[X+16],cu[X+16],cd[X+16];
static double invB,q;
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
struct Rng{ull s;ull next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}int below(int n){return (unsigned)(((next()>>32)*(ull)n)>>32);}double u(){return (next()>>11)*0x1p-53;}} rng;
static double instr(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions;}
static double value(ll G,ll E,ll C){return log((QQ+G)*.001)-C*invB-2e-6*E;}
static int a[X+16],pos[X],PO[X+16],PP[X+16],pen[X+16];static ll G,E,C;static int viol;static double pr;
static float gum[8192+X];
static void tables(){q=1/((QQ+G)*.001);for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){float w=(i<N&&j<N&&i!=j)?S[i][j]*.001*q-2e-6*R[i][j]:(i==j&&i<N?-1.f:0.f);W[i][j]=w;WT[j][i]=w;}
 for(int i=0;i<=N;i++)for(int j=N+1;j<X;j++)W[i][j]=WT[i][j]=-1;for(int i=0;i<=N;i++)W[i][N]=i<N?0:-1,WT[i][N]=i<N?0:-1;}
static inline int over(int v,int k){return mult[v]*max(0,max(Lw[v]-k,k-Rw[v]));}
static void agent(int k){int v=a[k],x=a[k-1],y=a[k+1];RO[v]=-W[x][v]-W[v][y];LR[v]=x==D&&y==D?0:W[x][y];}
static void refresh(int l,int r){
 for(int k=l;k<=r;k++){int v=a[k];pos[v]=k;PO[k+1]=PO[k]+O[v];PP[k+1]=PP[k]+PI_[v];pen[k]=over(v,k);PH[v]=fP[v]*PO[k]-fO[v]*PP[k];}
 for(int k=max(1,l-1);k<=min(N,r+1);k++)agent(k);
 for(int k=max(1,l);k<=min(N+1,r+1);k++)lk[k]=(k==1||k==N+1)?0.f:W[a[k-1]][a[k]];
 float u0=cu[r+1],d0=cd[r+1];for(int k=l;k<=r;k++){int v=a[k];cu[k+1]=cu[k]+(over(v,k+1)-pen[k]);cd[k+1]=cd[k]+(over(v,k-1)-pen[k]);}
 u0=cu[r+1]-u0;d0=cd[r+1]-d0;if(u0!=0||d0!=0)for(int k=r+2;k<=N+1;k++)cu[k]+=u0,cd[k]+=d0;
}
alignas(32) static float hv[X];
static ll scans,gscans;
// value of filling the open slot (x,y) at position h with every agent, using their cached follow-up
static inline float fill(int x,int y,int h,const float*add){
 scans++;const VF*w=(VF*)W[x],*t=(VF*)WT[y],*A1=(VF*)add,*p=(VF*)fP,*o=(VF*)fO,*ph=(VF*)PH;VF*z=(VF*)hv;const float c1=PO[h],c2=PP[h];VF m=(VF){}-9.f;
 for(int i=0;i<NV;i++){VF v=w[i]+t[i]+A1[i]-(p[i]*c1-o[i]*c2-ph[i]);z[i]=v;m=v>m?v:m;}
 float b=-9;for(int i=0;i<8;i++)b=max(b,m[i]);return b;
}
static bool legal(int v,int h){for(int y:aft[v])if(pos[y]<h)return false;for(int y:bef[v])if(pos[y]>h)return false;return true;}
static vector<int> feasible(){
 vector<int> L(Lw,Lw+N),Rr(Rw,Rw+N),deg(N),o;for(int x=0;x<N;x++)deg[x]=bef[x].size();
 for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
 for(size_t i=0;i<o.size();i++)for(int y:aft[o[i]]){L[y]=max(L[y],L[o[i]]+1);if(!--deg[y])o.push_back(y);}
 for(int i=N-1;i>=0;i--)for(int y:aft[o[i]])Rr[o[i]]=min(Rr[o[i]],Rr[y]-1);
 for(int x=0;x<N;x++)deg[x]=bef[x].size();vector<char> used(N);vector<int> r;
 for(int k=1;k<=N;k++){int b=-1;for(int x=0;x<N;x++)if(!used[x]&&!deg[x]&&L[x]<=k&&(b<0||Rr[x]<Rr[b]))b=x;if(b<0){fprintf(stderr,"no start\n");exit(1);}used[b]=1;r.push_back(b);for(int y:aft[b])deg[y]--;}
 return r;
}
static int rep[X+16],nb[X+16],nps[X];
struct Exact{int lo,hi;ll dC,dG,dE;int dv;double d;};
struct Plan{int p,l,g,k;int hole[20],fil[20];};
static void exact(const Plan&m,Exact&z){
 int lo=min(m.g,m.p),hi=max(m.g-1,m.p+m.l-1);for(int i=1;i<=m.k;i++)lo=min(lo,m.hole[i]),hi=max(hi,m.hole[i]);
 for(int i=0;i<m.l;i++)rep[m.p+i]=-1;for(int i=0;i<m.k;i++)rep[m.hole[i]]=m.fil[i]+1;if(m.k)rep[m.hole[m.k]]=-1;
 int c0=lo;for(int s=lo;s<=hi+1;s++){if(s==m.g)for(int i=0;i<m.l;i++)nb[c0++]=a[m.p+i];if(s>hi)break;if(!rep[s])nb[c0++]=a[s];else if(rep[s]>0)nb[c0++]=rep[s]-1;}
 for(int i=0;i<m.l;i++)rep[m.p+i]=0;for(int i=0;i<=m.k;i++)rep[m.hole[i]]=0;
 nb[lo-1]=a[lo-1];nb[hi+1]=a[hi+1];ll c=0,co=0,t=PO[lo];int dv=0,dG=0,dE=0;
 for(int s=lo;s<=hi;s++){int v=nb[s];c+=t*PI_[v];t+=O[v];dv+=over(v,s)-pen[s];co+=(ll)PO[s]*PI_[a[s]];}
 for(int s=lo;s<=hi+1;s++)if(nb[s]!=a[s]||nb[s-1]!=a[s-1]){int x=nb[s-1],y=nb[s];if(x!=D&&y!=D)dG+=S[x][y],dE+=R[x][y];x=a[s-1];y=a[s];if(x!=D&&y!=D)dG-=S[x][y],dE-=R[x][y];}
 z.lo=lo;z.hi=hi;z.dC=c-co;z.dv=dv;z.dG=dG;z.dE=dE;z.d=log(1+dG*.001*q)-2e-6*dE-z.dC*invB-pr*dv;
}
static bool order(const Exact&z,const Plan&m){
 for(int s=z.lo;s<=z.hi;s++)nps[nb[s]]=s;
 auto at=[&](int v){int s=pos[v];return s>=z.lo&&s<=z.hi?nps[v]:s;};
 auto ok=[&](int v){int s=nps[v];for(int y:aft[v])if(at(y)<s)return false;for(int y:bef[v])if(at(y)>s)return false;return true;};
 for(int i=0;i<m.l;i++)if(!ok(a[m.p+i]))return false;for(int i=0;i<m.k;i++)if(!ok(m.fil[i]))return false;return true;
}
// undo log: original occupants of the touched range
static int ulo,uhi,ua[X+16];static ll uG,uE,uC;static int uv;
static void begin(){ulo=N+2;uhi=0;uG=G;uE=E;uC=C;uv=viol;}
static void install(const Exact&z){
 if(uhi<ulo){ulo=z.lo;uhi=z.hi;memcpy(ua+ulo,a+ulo,(uhi-ulo+1)*4);}
 else{if(z.lo<ulo)memcpy(ua+z.lo,a+z.lo,(ulo-z.lo)*4),ulo=z.lo;if(z.hi>uhi)memcpy(ua+uhi+1,a+uhi+1,(z.hi-uhi)*4),uhi=z.hi;}
 memcpy(a+z.lo,nb+z.lo,(z.hi-z.lo+1)*4);G+=z.dG;E+=z.dE;C+=z.dC;viol+=z.dv;refresh(z.lo,z.hi);
}
static void rollback(){if(uhi>=ulo){memcpy(a+ulo,ua+ulo,(uhi-ulo+1)*4);G=uG;E=uE;C=uC;viol=uv;refresh(ulo,uhi);}}
static int Q[4*X],qh,qt;static bool inq[X];
static void push(int v){if(v!=D&&!inq[v]){inq[v]=1;Q[qt++&(2*X-1)]=v;}}
static int lkd[X],stamp;static float VR;
static void hole1(int v){int k=pos[v];int s=lkd[v];V[v]=fill(a[k-1],a[k+1],k,LR);(void)s; // LR includes the closing link; add removal below
}
alignas(32) static float CL[X]; // removal and closing
static void caches(int v){int k=pos[v];V[v]=fill(a[k-1],a[k+1],k,CL);A[v]=RO[v]+max(LR[v],V[v]-VR);}
static void mark(const Exact&z){ // refresh cached follow-ups and queue the agents whose links changed
 static int t[X];int n=0;for(int s=z.lo;s<=z.hi+1;s++)if(s==z.lo||s==z.hi+1||true){int x=a[s-1],y=a[s];(void)x;(void)y;}
 for(int s=max(1,z.lo-1);s<=min(N,z.hi+1);s++){int v=a[s];float c=RO[v]+LR[v];if(c!=CL[v]){CL[v]=c;t[n++]=v;}}
 for(int i=0;i<n;i++)caches(t[i]),push(t[i]);
}
static ll tries,exs,apps;static int DM;
// follow the hole left by a planned removal; cur = value so far without closing; returns true if installed
static bool chase(Plan&m,double cur,int x,int y,int h,double need){
 auto shift=[&](int hh){return pr*m.l*(hh>=m.g?cu[hh]-cu[m.g]:cd[m.g]-cd[hh+1]);};
 auto test=[&]{Exact z;exs++;exact(m,z);if(z.d<=need)return false;if(C+z.dC>BB&&z.dC>0)return false;if(!order(z,m))return false;install(z);mark(z);apps++;return true;};
 if(cur+((x==D&&y==D)?0:W[x][y])-shift(h)>need&&test())return true;
 for(int d=0;d<DM;d++){
  float top=fill(x,y,h,A);if(cur+top<=need)return false;
  const float thr=need-cur;int bu=-1,cc=-1;float bv=thr,cv=thr;
  for(int i=0;i<NV;i++){VI c=((VF*)hv)[i]>thr;for(int j=0;j<8;j++)if(c[j]){
   int v=i*8+j;if(v>=N||lkd[v]==stamp)continue;float fv=hv[v]-pr*(over(v,h)-pen[pos[v]]);if(fv<=thr)continue;if(!legal(v,h))continue;
   float clo=fv-A[v]+CL[v]-shift(pos[v]);if(clo>cv)cv=clo,cc=v;if(fv>bv)bv=fv,bu=v;}}
  if(cc>=0){m.fil[m.k]=cc;m.hole[m.k+1]=pos[cc];m.k++;if(test())return true;m.k--;}
  if(bu<0||d+1==DM)return false;
  int v=bu,s=pos[v];cur+=hv[v]-A[v]+RO[v]-pr*(over(v,h)-pen[s]);m.fil[m.k]=v;m.hole[++m.k]=s;lkd[v]=stamp;h=s;x=a[s-1];y=a[s+1];lkd[x]=lkd[y]=stamp;
 }
 return false;
}
static float gv[X+16];
// move block [p,p+l) somewhere else; noise>0 picks a random good gap
static bool relocate(int p,int l,double need,float noise,const float*no){
 tries++;gscans++;int u=a[p],w=a[p+l-1],x=a[p-1],y=a[p+l];float bo=0,bp=0;int cp=0,gl=1,gr=N+1;
 for(int i=0;i<l;i++){int v=a[p+i];bo+=fO[v];bp+=fP[v];cp+=pen[p+i];gl=max(gl,Lw[v]-i-2);gr=min(gr,Rw[v]-i+3);for(int y:bef[v]){int s=pos[y];if(s<p)gl=max(gl,s+1);}for(int y:aft[v]){int s=pos[y];if(s>=p+l)gr=min(gr,s);}}
 if(gl>gr)return false;
 const double rem=-lk[p]-lk[p+l]+pr*cp;const float ph=bp*PO[p]-bo*PP[p];const float*wi=WT[u],*wo=W[w];
 for(int s=gl;s<=gr;s++)gv[s]=wi[a[s-1]]+wo[a[s]]-lk[s]-(bp*PO[s]-bo*PP[s]-ph);
 float bg=-1e9,bt=0;int g=-1;
 for(int s=gl;s<=gr;s++){if(s>=p&&s<=p+l)continue;float v=gv[s];int at=s<=p?s:s-l,c=at<Lw[u]?Lw[u]-at:at+l-1>Rw[w]?at+l-1-Rw[w]:0;v-=pr*mult[u]*c;float t=noise>0?v+noise*no[s]:v;if(t>bg)bg=t,bt=v,g=s;}
 if(g<0)return false;
 stamp++;for(int i=0;i<l;i++)lkd[a[p+i]]=stamp;lkd[a[g-1]]=lkd[a[g]]=lkd[x]=lkd[y]=stamp;
 Plan m;m.p=p;m.l=l;m.g=g;m.k=0;m.hole[0]=p;
 return chase(m,rem+bt,x,y,p,need);
}
// bring an agent (and the chain it opens) between a[g-1] and a[g]
static bool attract(int g,double need){
 tries++;int x=a[g-1],y=a[g];if(x==D&&y==D)return false;float top=fill(x,y,g,A);const float thr=need+lk[g];if(top<=thr)return false;
 int c[8];float cv[8];int n=0;
 for(int i=0;i<NV;i++){VI k=((VF*)hv)[i]>thr;for(int j=0;j<8;j++)if(k[j]){int v=i*8+j;if(v>=N||v==x||v==y)continue;int at=pos[v]<g?g-1:g;float fv=hv[v]-pr*(over(v,at)-pen[pos[v]]);if(fv<=thr||!legal(v,pos[v]<g?g-1:g))continue;
  int z=n<8?n++:7;if(z==7&&n==8&&fv<=cv[7]&&c[7]>=0&&n>7&&cv[7]>fv)continue;while(z&&cv[z-1]<fv)c[z]=c[z-1],cv[z]=cv[z-1],z--;c[z]=v;cv[z]=fv;}}
 for(int t=0;t<min(n,3);t++){
  int v=c[t],p=pos[v];stamp++;lkd[v]=lkd[x]=lkd[y]=stamp;int L=a[p-1],R=a[p+1];lkd[L]=lkd[R]=stamp;if(g==p||g==p+1)continue;
  Plan m;m.p=p;m.l=1;m.g=g;m.k=0;m.hole[0]=p;if(chase(m,cv[t]-A[v]+RO[v]-lk[g],L,R,p,need))return true;
 }
 return false;
}
int main(){
 if(scanf("%d %lld %lld",&N,&L0,&BB)!=3)return 1;D=N;invB=1./BB;NV=(N+1+7)/8;
 for(int i=0;i<N;i++){double q;int o,p,po;scanf("%lf %d %d %d",&q,&o,&p,&po);QQ+=llround(q*1000);O[i]=o;PI_[i]=p;base_+=(ll)p*L0+(ll)po*o;fP[i]=p*invB;fO[i]=o*invB;mult[i]=4;}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);S[i][j]=lround(v*1000);}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);R[i][j]=lround(v*1000);}
 int M;scanf("%d",&M);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);aft[a-1].push_back(b-1);bef[b-1].push_back(a-1);}
 for(int i=0;i<N;i++)scanf("%d %d",Lw+i,Rw+i);
 rng.s=opt("SEED",1)*7919+88172645463325252ull;for(int i=0;i<20;i++)rng.next();for(float&x:gum)x=-log(-log(rng.u()+1e-12))-.577;
 double BUD=opt("UNITS",1)*2.5e10;double upper=QQ*.001+100.*(N-1);DM=opt("DEPTH",4);
 vector<int> s0=feasible();a[0]=a[N+1]=D;for(int i=0;i<N;i++)a[i+1]=s0[i];
 for(int k=1;k<=N;k++){if(k<N)G+=S[a[k]][a[k+1]],E+=R[a[k]][a[k+1]];}
 G+=30000ll*N;tables();G-=30000ll*N;const double link=100*q;for(int i=N;i<X;i++)RO[i]=LR[i]=V[i]=A[i]=CL[i]=-1;
 PO[1]=PP[1]=0;refresh(1,N);C=base_;for(int k=1;k<=N;k++)C+=(ll)PO[k]*PI_[a[k]],viol+=pen[k];
 double T0=opt("T0",.1)*link,T1=opt("T1",.02)*link,P0=opt("P0",.1)*link/4,P1=opt("P1",.3)*link/4,KN=opt("KN",3)*link*.1,KE=opt("KE",3)*link,T=T0;pr=P0;VR=opt("VR",0)*link;
 auto all=[&]{for(int v=0;v<N;v++)CL[v]=RO[v]+LR[v];for(int v=0;v<N;v++)caches(v);};all();
 auto descend=[&]{while(qh<qt){int v=Q[qh++&(2*X-1)];inq[v]=0;
   for(int r=0;r<3;r++){if(relocate(pos[v],1,1e-9,0,0)){push(v);break;}if(attract(pos[v]+1,1e-9)){push(v);break;}if(r==0&&pos[v]<N&&relocate(pos[v],2,1e-9,0,0)){push(v);break;}break;}}
  qh=qt=0;};
 for(int k=1;k<=N;k++)push(a[k]);double b0=instr();descend();
 ll it=0,kept=0,kicks=0;double bestF=-1e9;static int bestA[X];double ctl=1;int fs=0,ns=0,adj=0;double f=0,nextp=0;
 fprintf(stderr,"first descent %.4f viol %d instr %.2e\n",100*exp(value(G,E,C))/upper,viol,instr()-b0);
 for(;;it++){
  if(!(it&63)){f=(instr()-b0)/BUD;if(f>=1)break;T=T0*pow(T1/T0,f);pr=ctl*P0*pow(P1/P0,f);ns++;fs+=!viol;
   if(ns==32){ctl=min(4.,max(.04,ctl*exp(.1*(.18*32-fs)/5.76)));ns=fs=0;adj++;
    if(adj%4==0){for(int k=1;k<=N;k++){int&m=mult[a[k]];m=min(20,max(4,m+(pen[k]?2:-1)));}tables();cu[1]=cd[1]=0;refresh(1,N);viol=0;for(int k=1;k<=N;k++)viol+=pen[k];all();}
    if(getenv("VERB")&&f>=nextp)nextp+=.06,fprintf(stderr,"%.2f T %.3f P %.3f viol %d kicks %lldk kept %.1f%% applied %.2f scans %.1f per kick F %.4f best %.4f\n",f,T/link,pr*4/link,viol,it/1000,100.*kept/it,double(apps)/it,double(scans)/it,100*exp(value(G,E,C))/upper,100*exp(bestF)/upper);}}
  double F0=value(G,E,C)-pr*viol;begin();
  // kick: move a random agent or short block to a random good gap, whatever it costs up to KE
  int l=1+(rng.next()>>60<4)+(rng.next()>>60<2),p=1+rng.below(N+1-l);
  if(!relocate(p,l,-KE,KN,gum+(rng.next()&8191)))continue;
  descend();
  double d=value(G,E,C)-pr*viol-F0;
  if(d<T*log(rng.u()+1e-300)){int lo=ulo,hi=uhi;rollback();Exact z;z.lo=lo;z.hi=hi;for(int s=max(1,lo-1);s<=min(N,hi+1);s++){int v=a[s];float c=RO[v]+LR[v];if(c!=CL[v])CL[v]=c,caches(v);}continue;}
  kept++;if(!viol&&C<=BB){double F=value(G,E,C);if(F>bestF)bestF=F,memcpy(bestA,a+1,sizeof(int)*N);}
 }
 fprintf(stderr,"%lldk kicks, kept %.1f%%, per kick: %.1f scans %.1f gap scans %.2f exact %.2f applied; instr per kick %.0f; viol %d points %.4f\n",it/1000,100.*kept/it,double(scans)/it,double(gscans)/it,double(exs)/it,double(apps)/it,BUD/it,viol,100*exp(bestF)/upper);
 for(int i=0;i<N;i++)printf("%d ",bestA[i]+1);puts("");
}
