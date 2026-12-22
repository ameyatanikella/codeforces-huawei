// Plain anneal with very cheap proposals: candidate link + near third cut, soft windows, hard precedence.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;typedef unsigned long long ull;
const int X=520;
static int N,D;static ll L0,BB,QQ,base_;
static int O[X],PI_[X],S[X][X],R[X][X],Lw[X],Rw[X];static vector<int> bef[X],aft[X];
static float W[X][X];static int SC[X][32],PC[X][32];static float SW[X][32],PW[X][32];static double invB;static int KC=16;
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
struct Rng{ull s;ull next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}int below(int n){return (unsigned)(((next()>>32)*(ull)n)>>32);}double u(){return (next()>>11)*0x1p-53;}} rng;
static double now(){timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static double value(ll G,ll E,ll C){return log((QQ+G)*.001)-C*invB-2e-6*E;}
static int a[X],pos[X],PO[X],PP[X];static short LO[X+16],HI[X+16];static ll G,E,C;static int viol;
static double q;
static void lists(){
 for(int i=0;i<=N;i++)for(int j=0;j<=N;j++)W[i][j]=(i<N&&j<N&&i!=j)?S[i][j]*.001*q-2e-6*R[i][j]:0;
 vector<pair<double,int>> v;
 for(int i=0;i<N;i++){
  v.clear();for(int j=0;j<N;j++)if(j!=i&&find(bef[i].begin(),bef[i].end(),j)==bef[i].end()&&Lw[i]+1<=Rw[j]&&Lw[j]<=Rw[i]+1)v.push_back({-W[i][j],j});
  int k=min<int>(KC,v.size());partial_sort(v.begin(),v.begin()+k,v.end());for(int t=0;t<KC;t++)SC[i][t]=v[t<k?t:0].second,SW[i][t]=-v[t<k?t:0].first;
  v.clear();for(int j=0;j<N;j++)if(j!=i&&find(aft[i].begin(),aft[i].end(),j)==aft[i].end()&&Lw[j]+1<=Rw[i]&&Lw[i]<=Rw[j]+1)v.push_back({-W[j][i],j});
  k=min<int>(KC,v.size());partial_sort(v.begin(),v.begin()+k,v.end());for(int t=0;t<KC;t++)PC[i][t]=v[t<k?t:0].second,PW[i][t]=-v[t<k?t:0].first;
 }
}
static void rebuild(int l,int r){for(int i=l;i<r;i++){int v=a[i];pos[v]=i;PO[i+1]=PO[i]+O[v];PP[i+1]=PP[i]+PI_[v];LO[i]=Lw[v]-1-i;HI[i]=i+1-Rw[v];}}
typedef short VS __attribute__((vector_size(16)));
static inline int range(int l,int r,int sh){ // summed violation of positions [l,r) after a shift
 static const VS id={0,1,2,3,4,5,6,7};VS s{};const VS z{};
 for(int i=l;i<r;i+=8){VS x,y;memcpy(&x,LO+i,16);memcpy(&y,HI+i,16);x-=(short)sh;y+=(short)sh;x=x>y?x:y;x=x>z?x:z;if(i+8>r)x&=id<(short)(r-i);s+=x;}
 return s[0]+s[1]+s[2]+s[3]+s[4]+s[5]+s[6]+s[7];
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
int main(){
 if(scanf("%d %lld %lld",&N,&L0,&BB)!=3)return 1;D=N;invB=1./BB;
 for(int i=0;i<N;i++){double q;int o,p,po;scanf("%lf %d %d %d",&q,&o,&p,&po);QQ+=llround(q*1000);O[i]=o;PI_[i]=p;base_+=(ll)p*L0+(ll)po*o;}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);S[i][j]=lround(v*1000);}
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){double v;scanf("%lf",&v);R[i][j]=lround(v*1000);}
 int M;scanf("%d",&M);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);aft[a-1].push_back(b-1);bef[b-1].push_back(a-1);}
 for(int i=0;i<N;i++)scanf("%d %d",Lw+i,Rw+i);
 rng.s=opt("SEED",1)*7919+88172645463325252ull;for(int i=0;i<20;i++)rng.next();
 ll IT=opt("IT",4e7);double upper=QQ*.001+100.*(N-1);KC=opt("KC",16);
 vector<int> st=feasible();for(int i=0;i<N;i++)a[i]=st[i];rebuild(0,N);
 C=base_;for(int i=0;i<N;i++){C+=(ll)PO[i]*PI_[a[i]];if(i+1<N)G+=S[a[i]][a[i+1]],E+=R[a[i]][a[i+1]];}
 q=1/((QQ+80000.*(N-1))*.001);double link=100*q;lists();
 double T0=opt("T0",.3)*link,T1=opt("T1",.02)*link,P0=opt("P0",.02)*link,P1=opt("P1",.5)*link,T=T0,pr=P0;int LG=opt("LG",40),MIX=opt("MIX",4);
 ll acc=0,far=0,tested=0;double t0=now(),bestF=-1e9;static int bestA[X];int lastq=0;
 for(ll z=0;z<IT;z++){
  if(!(z&1023)){double f=double(z)/IT;T=T0*pow(T1/T0,f);pr=P0*pow(P1/P0,f);
   if(!(z&((1<<20)-1))){q=1/((QQ+G)*.001);lists();}
  }
  ull rr=rng.next();int x=(unsigned)(((rr&0xffffffff)*N)>>32),y;unsigned h=(rr>>32)&1023;int t=(h*h>>10)*KC>>10;float wn;
  if(rr>>42&1)y=SC[x][t],wn=SW[x][t];else{y=x;x=PC[y][t];wn=PW[y][t];}
  int i=pos[x]+1,j=pos[y];if(i==j)continue;int A,b,c,len=1+((rr>>43&7)>=(unsigned)MIX?int((rr>>46&0xffff)*LG>>16):int((rr>>46&0xffff)*3>>16));
  if(i<j){if(rr>>62&1){A=i;b=j;c=min(N,j+len);}else{A=max(0,i-len);b=i;c=j;}}
  else{if(i-j<2)continue;A=j;c=i;b=rr>>62&1?min(i-1,j+len):max(j+1,i-len);}
  int u=A?a[A-1]:D,v=a[A],w=a[b-1],p=a[b],o=a[c-1],n=c<N?a[c]:D;
  double thr=T*log(rng.u()+1e-300);
  ll dC=(ll)(PO[c]-PO[b])*(PP[b]-PP[A])-(ll)(PO[b]-PO[A])*(PP[c]-PP[b]);
  double d=W[u][p]+W[o][v]+W[w][n]-W[u][v]-W[w][p]-W[o][n]-dC*invB;
  if(d+pr*viol<thr)continue;
  tested++;int lx=b-A,ly=c-b;
  if(C+dC>BB&&dC>0)continue;
  if(HI[A]+ly>8||LO[b]+lx>8)continue;
  int dv=range(A,b,ly)+range(b,c,-lx);if(viol)dv-=range(A,c,0);
  if(d-pr*dv<thr)continue;
  bool ok=true;
  if(lx<=ly){for(int k=A;k<b&&ok;k++)for(int s:aft[a[k]])if(pos[s]>=b&&pos[s]<c){ok=false;break;}}
  else for(int k=b;k<c&&ok;k++)for(int s:bef[a[k]])if(pos[s]>=A&&pos[s]<b){ok=false;break;}
  if(!ok)continue;
  G+=S[u][p]+S[o][v]+S[w][n]-S[u][v]-S[w][p]-S[o][n];E+=R[u][p]+R[o][v]+R[w][n]-R[u][v]-R[w][p]-R[o][n];C+=dC;viol+=dv;
  rotate(a+A,a+b,a+c);rebuild(A,c);acc++;
  if(!viol&&C<=BB&&z>IT/2){double F=value(G,E,C);if(F>bestF)bestF=F,memcpy(bestA,a,sizeof a);}
 }
 fprintf(stderr,"%.1fM proposals %.2fs (%.0f ns), window tests %.1f%%, accepted %.2f%%, points %.4f\n",IT/1e6,now()-t0,(now()-t0)*1e9/IT,100.*tested/IT,100.*acc/IT,100*exp(bestF)/upper);
 for(int i=0;i<N;i++)printf("%d ",bestA[i]+1);puts("");
}
