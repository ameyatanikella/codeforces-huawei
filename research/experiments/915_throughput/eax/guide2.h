// Link odds from a priced path model (see guide.h). Agents get reusable slots while their window is open, so each step is a small dense product.
struct Guide{
 typedef float Z __attribute__((vector_size(32)));
 alignas(32) float M[512][512],g[505][512],al[505][512],be[505][512],base[505][512],odds[505][512];
 float W[505][512],V[505][512],el[512];
 double lam[505],beta=10,unit=1;int evals=0,slot[505],K=0,ra[512],ca[512];bool ready=false;
 vector<int> in[506],out[506];
 struct Pair{int a,b;vector<float> f,h;};vector<Pair> pr;
 double T[506],Q[506];
 static float ex(float x){x=max(x,-60.f);union{float f;int i;}u;float t=x*1.44269504f;int n=int(t+200.f)-200;float r=(t-n)*.693147181f;u.i=(n+127)<<23;return u.f*(1+r*(1+r*(.5f+r*(.1666667f+r*(.0416667f+r*.0083333f)))));}
 void curves(const int*p){T[0]=0;for(int k=0;k<N;k++)T[k+1]=T[k]+O[p[k]];Q[N]=0;for(int k=N;k--;)Q[k]=Q[k+1]+PIN[p[k]];}
 void start(double invQG){
  unit=100*invQG;for(int k=0;k<=N;k++)in[k].clear(),out[k].clear();for(int j=0;j<N;j++)in[lo[j]].push_back(j),out[hi[j]+1].push_back(j);
  vector<int> fr;K=0;for(int k=0;k<N;k++){for(int j:out[k])fr.push_back(slot[j]);for(int j:in[k]){if(fr.empty())slot[j]=K++;else slot[j]=fr.back(),fr.pop_back();}}
  K=(K+7)/8*8;
  float c=beta/unit;for(int i=0;i<N;i++)for(int j=0;j<N;j++)W[i][j]=V[j][i]=i==j?0:ex(c*float(sv(i,j)*(unit*.01)-.002*rv(i,j))-beta);
  pr.clear();for(int a=0;a<N;a++)for(int b:succ[a])if(hi[a]>=lo[b])pr.push_back({a,b,vector<float>(hi[a]-lo[a]+1,1),vector<float>(hi[b]-lo[b]+1,1)});fill_n(lam,N,0.);nh=0;
 }
 void nodes(){ // position profit and precedence messages, by slot
  static float w[505][512];double c=beta*INV_B/unit;
  for(int j=0;j<N;j++){double b=1e300;for(int k=lo[j];k<=hi[j];k++)b=min(b,PIN[j]*T[k]+O[j]*Q[k+1]);for(int k=lo[j];k<=hi[j];k++)w[j][k]=ex(-c*(PIN[j]*T[k]+O[j]*Q[k+1]-b));}
  auto mul=[&](int j,const vector<float>&v){float*x=w[j]+lo[j];for(size_t i=0;i<v.size();i++)x[i]=max(x[i]*v[i],1e-24f);};
  for(auto&e:pr)mul(e.a,e.f),mul(e.b,e.h);
  memset(base,0,sizeof base);for(int j=0;j<N;j++)for(int k=lo[j];k<=hi[j];k++)base[k][slot[j]]=w[j][k];
 }
 // M[r][c] = weight of the step from the agent in column slot c (position k-1) to the agent in row slot r (position k)
 void row(int r){int b=ra[r];if(b<0){memset(M[r],0,K*4);return;}for(int c=0;c<K;c++)M[r][c]=ca[c]<0?0:V[b][ca[c]];}
 void col(int c){int a=ca[c];for(int r=0;r<K;r++)M[r][c]=a<0||ra[r]<0?0:W[a][ra[r]];}
 double eval(const double*l,double*gr){
  ++evals;double z=0;const int n=K/8;for(int j=0;j<N;j++)el[j]=ex(beta*l[j]);
  static float es[512];memset(es,0,sizeof es);fill_n(ra,512,-1);fill_n(ca,512,-1);
  for(int k=0;k<N;k++){ // forward
   for(int j:in[k])es[slot[j]]=el[j];
   Z*G=(Z*)g[k],*b=(Z*)base[k],*e=(Z*)es;for(int i=0;i<n;i++)G[i]=b[i]*e[i];
   Z*A=(Z*)al[k];
   if(!k){for(int i=0;i<n;i++)A[i]=G[i];for(int j:in[0])ca[slot[j]]=ra[slot[j]]=j;for(int r=0;r<K;r++)row(r);}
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
  // M now links position N-1 to itself: step the columns back before each use
  for(int c=0;c<K;c++)be[N-1][c]=ra[c]>=0;
  for(int k=N-1;k>0;k--){ // columns: agents of k-1, rows: agents of k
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
  for(int j=0;j<N;j++)gr[j]=-1,z-=beta*l[j];
  for(int k=0;k<=N;k++){for(int j:out[k])gr[j]+=vis[slot[j]],vis[slot[j]]=0;if(k==N)break;
   Z*A=(Z*)al[k],*b=(Z*)be[k],*v=(Z*)vis,s{};for(int i=0;i<n;i++)s+=A[i]*b[i];float t=0;for(int i=0;i<8;i++)t+=s[i];t=1/t;for(int i=0;i<n;i++)v[i]+=A[i]*b[i]*t;}
  return z/beta+N-1;
 }
 float at(int k,int j){return al[k][slot[j]]*be[k][slot[j]];}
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
  return err;
 }
 void norm(){for(int k=0;k<N;k++){float s=0;for(int i=0;i<K;i++)s+=al[k][i]*be[k][i];s=1/s;for(int i=0;i<K;i++)be[k][i]*=s;}}
 void messages(float damp){ // chance that the partner stands on the right side, without this pair's own message
  static float c[512];
  for(auto&e:pr){int a=e.a,b=e.b,la=lo[a],lb=lo[b];float t=0,u=0;const int A=hi[a],B0=hi[b];
   for(int k=lb;k<=B0;k++)t+=c[k]=at(k,b)/e.h[k-lb];
   for(int k=max(A,B0);k>=la;k--){if(k<=A){float&f=e.f[k-la];f+=((t>0?max(1e-4f,u/t):1)-f)*damp;}if(k>=lb&&k<=B0)u+=c[k];}
   // own message was just changed, so use the marginal against the previous one kept in d
   (void)0;}
 }
 vector<vector<float>> old;
 void messages2(float damp){static float c[512],d[512];
  for(auto&e:pr){const int a=e.a,b=e.b,la=lo[a],lb=lo[b],ha=hi[a],hb=hi[b];float t=0,u=0,q=0,v=0;
   for(int k=lb;k<=hb;k++)t+=c[k]=at(k,b)/e.h[k-lb];for(int k=la;k<=ha;k++)q+=d[k]=at(k,a)/e.f[k-la];
   for(int k=max(ha,hb);k>=la;k--){if(k<=ha){float&f=e.f[k-la];f+=((t>0?max(1e-4f,u/t):1)-f)*damp;}if(k>=lb&&k<=hb)u+=c[k];}
   for(int k=min(la,lb);k<=hb;k++){if(k>=lb){float&f=e.h[k-lb];f+=((q>0?max(1e-4f,v/q):1)-f)*damp;}if(k>=la&&k<=ha)v+=d[k];}}
 }
 void meanCurves(double damp){double t=0;static double o[505],p[505];for(int k=0;k<N;k++)o[k]=p[k]=0;
  for(int j=0;j<N;j++)for(int k=lo[j];k<=hi[j];k++){float x=at(k,j);o[k]+=x*O[j];p[k]+=x*PIN[j];}
  for(int k=0;k<N;k++)T[k]+=(t-T[k])*damp,t+=o[k];t=0;for(int k=N;k--;)t+=p[k],Q[k]+=(t-Q[k])*damp;}
 void finish(){ // odds of every link
  static float a2[505][512],b2[505][512];memset(a2,0,sizeof a2);memset(b2,0,sizeof b2);
  for(int k=0;k+1<N;k++){} 
  // per agent: a2[i][k] forward mass, b2[j][k] backward mass one position later
  for(int k=0;k+1<N;k++){}
  static float sc[505];
  for(int j=0;j<N;j++)for(int k=lo[j];k<=hi[j];k++){a2[j][k]=al[k][slot[j]];if(k)b2[j][k-1]=g[k][slot[j]]*be[k][slot[j]];}
  // scale so that each position step sums to one: sum over j of al[k+1][j]-unnormalised
  for(int k=0;k+1<N;k++){sc[k]=0;}
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)odds[i][j]=0;
  // normalisation: sum_i a2[i][k]*W[i][j]*b2[j][k] over i,j. al[k+1]=(M*al[k])*g/z  =>  sum = z_{k+1} * sum al[k+1]*be[k+1]
  for(int k=0;k+1<N;k++){double s=0;for(int j=0;j<N;j++)if(lo[j]<=k+1&&k+1<=hi[j]){float t=0;for(int i=0;i<N;i++)t+=a2[i][k]*V[j][i];s+=t*b2[j][k];}sc[k]=1/s;}
  for(int j=0;j<N;j++)for(int k=0;k+1<N;k++)b2[j][k]*=sc[k];
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){int l=max(lo[i],lo[j]-1),r=min(hi[i],hi[j]-1);if(l>r||i==j)continue;float t=0;const float*x=a2[i],*y=b2[j];for(int k=l;k<=r;k++)t+=x[k]*y[k];odds[i][j]=t*W[i][j];}
 }
 void run(const int*p,double iq,double bt,int R,int steps,double tol,float damp){
  beta=bt;start(iq);curves(p);
  for(int r=0;r<=R;r++){nodes();solve(steps,tol);norm();if(r<R)messages2(damp),meanCurves(.8);}finish();ready=true;}
};
