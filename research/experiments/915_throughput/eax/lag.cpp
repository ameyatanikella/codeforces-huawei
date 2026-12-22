// Bound on the best possible route: layered graph (agent, position), cost linearised around a reference route,
// "visit every agent once" priced by multipliers. Smoothed (sum-product) dual ascent, then a hard max-path bound.
#include <bits/stdc++.h>
using namespace std;typedef long long ll;
static int N;static ll L0,BB,QQ,base_;static vector<int> O,PI_,Lw,Rw;static vector<vector<int>> S,R;static vector<vector<int>> bef,aft;
static double opt(const char*k,double d){const char*e=getenv(k);return e?atof(e):d;}
static double secs(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(int c,char**v){
 FILE*f=fopen(v[1],"r");if(!f||fscanf(f,"%d %lld %lld",&N,&L0,&BB)!=3)return 1;O.resize(N);PI_=Lw=Rw=O;bef.resize(N);aft.resize(N);
 for(int i=0;i<N;i++){double q;int o,p,po;if(fscanf(f,"%lf %d %d %d",&q,&o,&p,&po)!=4)return 1;QQ+=llround(q*1000);O[i]=o;PI_[i]=p;base_+=(ll)p*L0+(ll)po*o;}
 S.assign(N,vector<int>(N));R=S;for(auto*m:{&S,&R})for(auto&r:*m)for(int&x:r){double d;if(fscanf(f,"%lf",&d)!=1)return 1;x=lround(d*1000);}
 int M;if(fscanf(f,"%d",&M)!=1)return 1;for(int i=0;i<M;i++){int a,b;if(fscanf(f,"%d %d",&a,&b)!=2)return 1;aft[a-1].push_back(b-1);bef[b-1].push_back(a-1);}
 for(int i=0;i<N;i++){if(fscanf(f,"%d %d",&Lw[i],&Rw[i])!=2)return 1;}
 // tighten windows by precedence
 {vector<int> deg(N),o;for(int x=0;x<N;x++)deg[x]=bef[x].size();for(int x=0;x<N;x++)if(!deg[x])o.push_back(x);
  for(size_t i=0;i<o.size();i++)for(int y:aft[o[i]]){Lw[y]=max(Lw[y],Lw[o[i]]+1);if(!--deg[y])o.push_back(y);}
  for(int i=N-1;i>=0;i--)for(int y:aft[o[i]])Rw[o[i]]=min(Rw[o[i]],Rw[y]-1);}
 // reference: best route in the pool
 ifstream pf(v[2]);string line;vector<vector<int>> P;while(getline(pf,line)){istringstream is(line);vector<int> r;int x;while(is>>x)r.push_back(x-1);if((int)r.size()==N)P.push_back(r);}
 auto parts=[&](const vector<int>&r,ll&G,ll&E,ll&C){G=E=0;C=base_;ll t=0;for(int k=0;k<N;k++){if(k)G+=S[r[k-1]][r[k]],E+=R[r[k-1]][r[k]];C+=t*PI_[r[k]];t+=O[r[k]];}};
 auto F=[&](const vector<int>&r){ll G,E,C;parts(r,G,E,C);return log((QQ+G)*.001)-double(C)/BB-2e-6*E;};
 int b=0;for(size_t i=0;i<P.size();i++)if(F(P[i])>F(P[b]))b=i;vector<int> ref=P[b];ll G,E,C;parts(ref,G,E,C);const double F0=F(ref),q=1/((QQ+G)*.001),unit=100*q,iB=1./BB;const double up=QQ*.001+100.*(N-1);
 printf("%s: pool of %zu, best %.4f points, others",v[1]+string(v[1]).rfind('/')+1,P.size(),100*exp(F0)/up);for(size_t i=0;i<P.size();i++)printf(" %.4f",100*exp(F(P[i]))/up);printf("; link unit %.6f = %.4f points\n",unit,unit*100*exp(F0)/up);
 vector<ll> T(N+2),PS(N+3);for(int k=1;k<=N;k++)T[k+1]=T[k]+O[ref[k-1]];for(int k=N;k>=1;k--)PS[k]=PS[k+1]+PI_[ref[k-1]];
 double K=0;for(int k=1;k<=N;k++)K-=double(PI_[ref[k-1]])*T[k]; // C-base = sum PI*T + sum O*PS(k+1) + K
 // position profit in link units
 vector<vector<int>> A(N+1);for(int k=1;k<=N;k++)for(int j=0;j<N;j++)if(Lw[j]<=k&&k<=Rw[j])A[k].push_back(j);
 vector<vector<double>> pos(N+1);double refsum=0;
 for(int k=1;k<=N;k++){for(int j:A[k])pos[k].push_back(-(double(PI_[j])*T[k]+double(O[j])*PS[k+1])*iB/unit);}
 // center per agent to keep numbers small (constant shift restored below)
 vector<double> cen(N,-1e18);for(int k=1;k<=N;k++)for(size_t i=0;i<A[k].size();i++)cen[A[k][i]]=max(cen[A[k][i]],pos[k][i]);
 double shift=0;for(double x:cen)shift+=x;for(int k=1;k<=N;k++)for(size_t i=0;i<A[k].size();i++)pos[k][i]-=cen[A[k][i]];
 vector<vector<double>> w(N,vector<double>(N));for(int i=0;i<N;i++)for(int j=0;j<N;j++)w[i][j]=i==j?-1e9:(S[i][j]*.001*q-2e-6*R[i][j])/unit;
 auto lin=[&](const vector<int>&r){double s=0;for(int k=1;k<=N;k++){int j=r[k-1];s+=-(double(PI_[j])*T[k]+double(O[j])*PS[k+1])*iB/unit-cen[j];if(k>1)s+=w[r[k-2]][j];}return s;};
 refsum=lin(ref);printf("reference value in link units %.3f; pool linear minus true:",refsum);for(auto&r:P)printf(" %.3f",(lin(r)-refsum)-(F(r)-F0)/unit);puts("");
 vector<double> lam(N,0);const double tl=opt("SEC",20);double beta=opt("B0",4),b1=opt("B1",150);int iters=opt("ITERS",600);double eta=opt("ETA",.7);
 vector<vector<float>> al(N+1),be(N+1),g(N+1);for(int k=1;k<=N;k++){size_t z=(A[k].size()+15)/16*16;al[k].resize(z);be[k].resize(z);g[k].resize(z);}
 vector<vector<float>> W(N,vector<float>(N)),WT=W;double lastb=-1,t0=secs();double hard=1e18,bestU=1e18;vector<double> vis(N);
 auto maxpath=[&](vector<int>*path){ // hard bound with present multipliers
  double sl=0;for(double x:lam)sl+=x;vector<double> V(N,-1e18),X;vector<vector<int>> from(N+1,vector<int>());for(size_t i=0;i<A[1].size();i++)V[A[1][i]]=pos[1][i]+lam[A[1][i]];
  for(int k=2;k<=N;k++){X.assign(N,-1e18);from[k].assign(N,-1);for(size_t y=0;y<A[k].size();y++){int j=A[k][y];double m=-1e18;int a=-1;for(int i:A[k-1]){double z=V[i]+w[i][j];if(z>m)m=z,a=i;}X[j]=m+pos[k][y]+lam[j];from[k][j]=a;}V.swap(X);}
  int e=max_element(V.begin(),V.end())-V.begin();double r=V[e]-sl;if(path){path->assign(N,0);for(int k=N;k>=1;k--){(*path)[k-1]=e;e=from[k].empty()?-1:from[k][e];}}return r;};
 double U=0;
 for(int it=0;it<iters&&secs()-t0<tl;it++){
  beta=opt("B0",4)*pow(b1/opt("B0",4),min(1.,it/(.7*iters)));
  if(fabs(beta-lastb)/beta>.02||it==0){lastb=beta;for(int i=0;i<N;i++)for(int j=0;j<N;j++)W[i][j]=WT[j][i]=i==j?0:exp(beta*(w[i][j]-1));}
  const double B=lastb;double lz=0;static float buf[512],row[512];
  for(int k=1;k<=N;k++){for(size_t y=0;y<A[k].size();y++)g[k][y]=exp(B*(pos[k][y]+lam[A[k][y]]));}
  // forward: al[k][y] includes own weight
  for(size_t y=0;y<A[1].size();y++)al[1][y]=g[1][y];
  for(int k=1;k<=N;k++){double s=0;if(k>1){const int m=A[k-1].size();
    fill(buf,buf+N,0.f);for(int i=0;i<m;i++)buf[A[k-1][i]]=al[k-1][i];
    for(size_t y=0;y<A[k].size();y++){const float*z=WT[A[k][y]].data();float t=0;for(int i=0;i<N;i++)t+=buf[i]*z[i];al[k][y]=t*g[k][y];}}
   for(size_t y=0;y<A[k].size();y++)s+=al[k][y];float r=1/s;for(size_t y=0;y<A[k].size();y++)al[k][y]*=r;lz+=log(s);}
  for(size_t y=0;y<A[N].size();y++)be[N][y]=1;
  for(int k=N-1;k>=1;k--){fill(buf,buf+N,0.f);for(size_t i=0;i<A[k+1].size();i++)buf[A[k+1][i]]=be[k+1][i]*g[k+1][i];double s=0;
   for(size_t y=0;y<A[k].size();y++){const float*z=W[A[k][y]].data();float t=0;for(int i=0;i<N;i++)t+=buf[i]*z[i];be[k][y]=t;s+=t;}float r=1/s;for(size_t y=0;y<A[k].size();y++)be[k][y]*=r;}
  fill(vis.begin(),vis.end(),0.);for(int k=1;k<=N;k++){double s=0;for(size_t y=0;y<A[k].size();y++)s+=al[k][y]*be[k][y];for(size_t y=0;y<A[k].size();y++)vis[A[k][y]]+=al[k][y]*be[k][y]/s;}
  double sl=0;for(double x:lam)sl+=x;U=(lz/B+(N-1))-sl;double err=0;for(double x:vis)err+=fabs(x-1);
  if(it%(iters/12)==0||it==iters-1){double h=maxpath(0);hard=min(hard,h);printf("it %d beta %.1f smooth bound +%.3f hard +%.3f (best +%.3f)  sum|visits-1| %.2f  %.2fs\n",it,B,U-refsum,h-refsum,hard-refsum,err,secs()-t0);fflush(stdout);}
  for(int j=0;j<N;j++)lam[j]-=eta/B*log(max(vis[j],1e-6));(void)row;
 }
 vector<int> path;double h=maxpath(&path);hard=min(hard,h);map<int,int> cnt;for(int x:path)cnt[x]++;int miss=N-cnt.size();
 printf("bound: %.3f link units above the best route = %.4f points; relaxed path misses %d agents\n",hard-refsum,(hard-refsum)*unit*100*exp(F0)/up,miss);
}
