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
