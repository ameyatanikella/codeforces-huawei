// Link odds from a priced path model: agents walk through positions, every agent is visited once on average (prices lam),
// "a before b" enters through messages between position distributions. odds[i][j] = chance that i is directly followed by j.
struct Guide{
 float W[505][512],V[505][512],al[505][512],be[505][512],g[505][512],base[505][512],x[505][512],odds[505][512];
 double lam[505]{},beta=10,unit=1;int evals=0;vector<int> A[505];
 struct Pair{int a,b;vector<float> f,h;};vector<Pair> pr;
 double T[506],Q[506];
 void curves(const int*p){T[0]=0;for(int k=0;k<N;k++)T[k+1]=T[k]+O[p[k]];Q[N]=0;for(int k=N;k--;)Q[k]=Q[k+1]+PIN[p[k]];}
 void weights(){for(int i=0;i<N;i++)for(int j=0;j<N;j++)W[i][j]=V[j][i]=i==j?0:expf(beta*((sv(i,j)*(unit*.01)-.002*rv(i,j))/unit-1));}
 void nodes(){ // position profit and precedence messages
  static float lg[505][512];memset(lg,0,sizeof lg);
  for(auto&e:pr){for(int k=lo[e.a];k<=hi[e.a];k++)lg[k][e.a]+=logf(e.f[k]);for(int k=lo[e.b];k<=hi[e.b];k++)lg[k][e.b]+=logf(e.h[k]);}
  memset(base,0,sizeof base);double c=beta*INV_B/unit;
  for(int j=0;j<N;j++){double b=1e300;for(int k=lo[j];k<=hi[j];k++)b=min(b,PIN[j]*T[k]+O[j]*Q[k+1]);for(int k=lo[j];k<=hi[j];k++)base[k][j]=expf(max(-60.,lg[k][j]-c*(PIN[j]*T[k]+O[j]*Q[k+1]-b)));}
 }
 double eval(const double*l,double*gr){
  ++evals;static float el[512],buf[512];double z=0;for(int j=0;j<N;j++)el[j]=expf(beta*l[j]);
  for(int k=0;k<N;k++)for(int j=0;j<N;j++)g[k][j]=base[k][j]*el[j];
  for(int k=0;k<N;k++){float s=0;if(!k)for(int j=0;j<N;j++)al[0][j]=g[0][j];else{memset(al[k],0,sizeof al[k]);for(int j:A[k]){float t=0;const float*v=V[j],*a=al[k-1];for(int i=0;i<N;i++)t+=a[i]*v[i];al[k][j]=t*g[k][j];}}
   for(int j=0;j<N;j++)s+=al[k][j];z+=log(s);s=1/s;for(int j=0;j<N;j++)al[k][j]*=s;}
  for(int j=0;j<N;j++)be[N-1][j]=1;
  for(int k=N-1;k--;){float s=0;for(int j=0;j<N;j++)buf[j]=be[k+1][j]*g[k+1][j];memset(be[k],0,sizeof be[k]);for(int j:A[k]){float t=0;const float*w=W[j];for(int i=0;i<N;i++)t+=buf[i]*w[i];be[k][j]=t;s+=t;}s=1/s;for(int j=0;j<N;j++)be[k][j]*=s;}
  for(int j=0;j<N;j++)gr[j]=-1,z-=beta*l[j];
  for(int k=0;k<N;k++){float s=0;for(int j=0;j<N;j++)s+=x[k][j]=al[k][j]*be[k][j];s=1/s;for(int j=0;j<N;j++)gr[j]+=x[k][j]*=s;}
  return z/beta+N-1;
 }
 // limited-memory quasi-Newton descent on the prices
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
   double st=min(1.,10/beta/mx),f2=0;int tr=0;for(;tr<8;tr++,st*=.35){for(int j=0;j<N;j++)l2[j]=lam[j]-st*d[j];f2=eval(l2,g2);if(f2<=f-1e-4*st*gd+1e-7*fabs(f))break;}
   if(tr==8){if(!nh)break;nh=0;continue;}
   int h=nh%H;for(int j=0;j<N;j++)sH[h][j]=l2[j]-lam[j],yH[h][j]=g2[j]-gr[j];double sy=dot(sH[h],yH[h]);if(sy>1e-12)rH[h]=1/sy,nh++;
   copy_n(l2,N,lam);copy_n(g2,N,gr);f=f2;}
  return err;
 }
 double messages(double damp){double ch=0;
  static double c[512];
  for(auto&e:pr){int a=e.a,b=e.b;double t=0,u=0;
   static float n1[512],n2[512];
   for(int k=lo[b];k<=hi[b];k++)t+=c[k]=x[k][b]/e.h[k];for(int k=N-1;k>=0;k--){n1[k]=t>0?max(1e-4,u/t):1;if(k>=lo[b]&&k<=hi[b])u+=c[k];}
   t=u=0;for(int k=lo[a];k<=hi[a];k++)t+=c[k]=x[k][a]/e.f[k];for(int k=0;k<N;k++){n2[k]=t>0?max(1e-4,u/t):1;if(k>=lo[a]&&k<=hi[a])u+=c[k];}
   for(int k=0;k<N;k++)ch+=x[k][a]*fabs(n1[k]-e.f[k])+x[k][b]*fabs(n2[k]-e.h[k]),e.f[k]+=(n1[k]-e.f[k])*damp,e.h[k]+=(n2[k]-e.h[k])*damp;}
  return ch;}
 void meanCurves(double damp){double t=0;static double q[506];for(int k=0;k<N;k++){T[k]+=(t-T[k])*damp;for(int j:A[k])t+=x[k][j]*O[j];}t=0;for(int k=N;k--;){for(int j:A[k])t+=x[k][j]*PIN[j];Q[k]+=(t-Q[k])*damp;}(void)q;}
 void start(double invQG){unit=100*invQG;for(int k=0;k<N;k++){A[k].clear();for(int j=0;j<N;j++)if(lo[j]<=k&&k<=hi[j])A[k].push_back(j);}
  pr.clear();for(int a=0;a<N;a++)for(int b:succ[a])if(hi[a]>=lo[b])pr.push_back({a,b,vector<float>(N,1),vector<float>(N,1)});fill_n(lam,N,0.);nh=0;}
 void finish(){memset(odds,0,sizeof odds);static float b2[512];
  for(int k=0;k+1<N;k++){for(int j=0;j<N;j++)b2[j]=g[k+1][j]*be[k+1][j];double Z=0;for(int i:A[k]){float t=0;for(int j=0;j<N;j++)t+=W[i][j]*b2[j];Z+=al[k][i]*t;}
   for(int i:A[k]){float z=al[k][i]/Z;for(int j=0;j<N;j++)odds[i][j]+=z*W[i][j]*b2[j];}}}
};
