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
 vector<double> lam(N,0);const double tl=opt("SEC",20);int iters=opt("ITERS",150);
 vector<vector<double>> al(N+1),be(N+1),g(N+1);for(int k=1;k<=N;k++){size_t z=A[k].size();al[k].resize(z);be[k].resize(z);g[k].resize(z);}
 vector<vector<double>> W(N,vector<double>(N)),WT=W;double t0=secs();double hard=1e18;vector<double> vis(N);
 auto maxpath=[&](vector<int>*path){
  double sl=0;for(double x:lam)sl+=x;vector<double> V(N,-1e18),X;vector<vector<int>> from(N+1,vector<int>());for(size_t i=0;i<A[1].size();i++)V[A[1][i]]=pos[1][i]+lam[A[1][i]];
  for(int k=2;k<=N;k++){X.assign(N,-1e18);from[k].assign(N,-1);for(size_t y=0;y<A[k].size();y++){int j=A[k][y];double m=-1e18;int a=-1;for(int i:A[k-1]){double z=V[i]+w[i][j];if(z>m)m=z,a=i;}X[j]=m+pos[k][y]+lam[j];from[k][j]=a;}V.swap(X);}
  int e=max_element(V.begin(),V.end())-V.begin();double r=V[e]-sl;if(path){path->assign(N,0);for(int k=N;k>=1;k--){(*path)[k-1]=e;e=from[k].empty()?-1:from[k][e];}}return r;};
 int evals=0;double B=0;vector<vector<double>> msg(N+2,vector<double>(N,0));// log weight added at (position, agent)
 vector<vector<double>> X(N,vector<double>(N+2,0));
 vector<pair<int,int>> pr;for(int a=0;a<N;a++)for(int b:aft[a])if(Rw[a]>=Lw[b])pr.push_back({a,b});vector<vector<double>> ma(pr.size(),vector<double>(N+2,1)),mb=ma;
 auto messages=[&](double damp){ // needs al,be of the current multipliers
  for(auto&r:X)fill(r.begin(),r.end(),0.);for(int k=1;k<=N;k++){double s=0;for(size_t y=0;y<A[k].size();y++)s+=al[k][y]*be[k][y];for(size_t y=0;y<A[k].size();y++)X[A[k][y]][k]=al[k][y]*be[k][y]/s;}
  double ch=0;vector<double> c(N+2);
  for(size_t e=0;e<pr.size();e++){auto[a,b]=pr[e];auto&m1=ma[e];auto&m2=mb[e];
   // to a: chance that b (without a's message) sits after k
   double t=0;for(int k=Lw[b];k<=Rw[b];k++)t+=c[k]=X[b][k]/max(m2[k],1e-9);double u=0;vector<double> n1(N+2,1),n2(N+2,1);
   for(int k=N;k>=1;k--){n1[k]=t>0?max(1e-4,u/t):1;if(k>=Lw[b]&&k<=Rw[b])u+=c[k];}
   t=0;for(int k=Lw[a];k<=Rw[a];k++)t+=c[k]=X[a][k]/max(m1[k],1e-9);u=0;for(int k=1;k<=N;k++){n2[k]=t>0?max(1e-4,u/t):1;if(k>=Lw[a]&&k<=Rw[a])u+=c[k];}
   for(int k=1;k<=N;k++){double z=pow(m1[k],1-damp)*pow(n1[k],damp);ch+=X[a][k]*fabs(log(z/m1[k]));m1[k]=z;z=pow(m2[k],1-damp)*pow(n2[k],damp);ch+=X[b][k]*fabs(log(z/m2[k]));m2[k]=z;}}
  for(auto&r:msg)fill(r.begin(),r.end(),0.);for(size_t e=0;e<pr.size();e++){auto[a,b]=pr[e];for(int k=1;k<=N;k++)msg[k][a]+=log(ma[e][k]),msg[k][b]+=log(mb[e][k]);}
  return ch;};
 auto setb=[&](double x){B=x;for(int i=0;i<N;i++)for(int j=0;j<N;j++)W[i][j]=WT[j][i]=i==j?0:exp(B*(w[i][j]-1));};
 auto eval=[&](const vector<double>&l){evals++;double lz=0;static double buf[512];
  for(int k=1;k<=N;k++)for(size_t y=0;y<A[k].size();y++)g[k][y]=exp(B*(pos[k][y]+l[A[k][y]])+msg[k][A[k][y]]);
  for(size_t y=0;y<A[1].size();y++)al[1][y]=g[1][y];
  for(int k=1;k<=N;k++){double s=0;if(k>1){const int m=A[k-1].size();fill(buf,buf+N,0.);for(int i=0;i<m;i++)buf[A[k-1][i]]=al[k-1][i];
    for(size_t y=0;y<A[k].size();y++){const double*z=WT[A[k][y]].data();double t=0;for(int i=0;i<N;i++)t+=buf[i]*z[i];al[k][y]=t*g[k][y];}}
   for(size_t y=0;y<A[k].size();y++)s+=al[k][y];double r=1/s;for(size_t y=0;y<A[k].size();y++)al[k][y]*=r;lz+=log(s);}
  for(size_t y=0;y<A[N].size();y++)be[N][y]=1;
  for(int k=N-1;k>=1;k--){fill(buf,buf+N,0.);for(size_t i=0;i<A[k+1].size();i++)buf[A[k+1][i]]=be[k+1][i]*g[k+1][i];double s=0;
   for(size_t y=0;y<A[k].size();y++){const double*z=W[A[k][y]].data();double t=0;for(int i=0;i<N;i++)t+=buf[i]*z[i];be[k][y]=t;s+=t;}double r=1/s;for(size_t y=0;y<A[k].size();y++)be[k][y]*=r;}
  fill(vis.begin(),vis.end(),0.);for(int k=1;k<=N;k++){double s=0;for(size_t y=0;y<A[k].size();y++)s+=al[k][y]*be[k][y];for(size_t y=0;y<A[k].size();y++)vis[A[k][y]]+=al[k][y]*be[k][y]/s;}
  double sl=0;for(double x:l)sl+=x;return (lz/B+(N-1))-sl;};
 // L-BFGS on the smoothed bound, sharpening step by step
 vector<double> betas;{string s=getenv("BETAS")?getenv("BETAS"):"5,10,20,40,80,160";stringstream ss(s);string x;while(getline(ss,x,','))betas.push_back(stod(x));}
 const int rounds=opt("ROUNDS",0);double ch=0;
 for(double bb:betas)for(int ro=0;ro<=rounds;ro++){setb(bb);if(ro){eval(lam);ch=messages(opt("DAMP",.6));}deque<pair<vector<double>,vector<double>>> hist;double f=eval(lam);vector<double> gr(N);for(int j=0;j<N;j++)gr[j]=vis[j]-1;
  int it=0;for(;it<iters&&secs()-t0<tl;it++){
   double err=0;for(double x:gr)err+=fabs(x);if(err<opt("TOL",1))break;
   vector<double> d=gr;vector<double> aa;for(int h=(int)hist.size()-1;h>=0;h--){auto&[s,y]=hist[h];double sy=0,sd=0;for(int j=0;j<N;j++)sy+=s[j]*y[j],sd+=s[j]*d[j];double z=sd/sy;aa.push_back(z);for(int j=0;j<N;j++)d[j]-=z*y[j];}
   if(!hist.empty()){auto&[s,y]=hist.back();double sy=0,yy=0;for(int j=0;j<N;j++)sy+=s[j]*y[j],yy+=y[j]*y[j];for(double&x:d)x*=sy/yy;}else for(double&x:d)x*=.5/bb;
   for(size_t h=0;h<hist.size();h++){auto&[s,y]=hist[h];double sy=0,yd=0;for(int j=0;j<N;j++)sy+=s[j]*y[j],yd+=y[j]*d[j];double z=yd/sy;double al_=aa[hist.size()-1-h];for(int j=0;j<N;j++)d[j]+=s[j]*(al_-z);}
   double gd=0,mx=0;for(int j=0;j<N;j++)gd+=gr[j]*d[j],mx=max(mx,fabs(d[j]));if(gd<=0){hist.clear();continue;}
   double st=min(1.,2./bb*5/max(mx,1e-12));vector<double> l2(N),g2(N);double f2=0;int tr=0;for(;tr<12;tr++,st*=.4){for(int j=0;j<N;j++)l2[j]=lam[j]-st*d[j];f2=eval(l2);if(f2<=f-1e-4*st*gd)break;}
   if(tr==12)break;for(int j=0;j<N;j++)g2[j]=vis[j]-1;vector<double> s(N),y(N);double sy=0;for(int j=0;j<N;j++)s[j]=l2[j]-lam[j],y[j]=g2[j]-gr[j],sy+=s[j]*y[j];
   if(sy>1e-12){hist.push_back({s,y});if(hist.size()>25)hist.pop_front();}lam=l2;f=f2;gr=g2;}
  if(ro<rounds)continue;eval(lam);if(rounds)printf("last message change %.2f\n",ch);
  {vector<vector<double>> Pm(N,vector<double>(N,0));for(int k=1;k<N;k++){double s=0;for(size_t y=0;y<A[k].size();y++)s+=al[k][y]*be[k][y];double Z=0;
    vector<double> b2(N,0);for(size_t y=0;y<A[k+1].size();y++)b2[A[k+1][y]]=g[k+1][y]*be[k+1][y];
    for(size_t y=0;y<A[k].size();y++){int i=A[k][y];double t=0;for(int j=0;j<N;j++)t+=W[i][j]*b2[j];Z+=al[k][y]*t;}
    for(size_t y=0;y<A[k].size();y++){int i=A[k][y];double z=al[k][y]/Z;for(int j=0;j<N;j++)Pm[i][j]+=z*W[i][j]*b2[j];}(void)s;}
   int lim[]={1,2,3,5,8,12,16,24};auto show=[&](const char*n,function<double(int,int)> key){vector<int> cnt(9,0);int tot=0;double mean=0;
     for(size_t q=0;q<P.size();q++)if((int)q!=b||P.size()==1)for(int k=1;k<N;k++){int i=P[q][k-1],j=P[q][k];double z=key(i,j);int r=1;for(int x=0;x<N;x++)if(x!=i&&key(i,x)>z)r++;tot++;mean+=min(r,60);for(int l=0;l<8;l++)cnt[l]+=r<=lim[l];}
     printf("   %-22s mean rank %5.2f | in top",n,mean/tot);for(int l=0;l<8;l++)printf(" %d:%.1f%%",lim[l],100.*cnt[l]/tot);puts("");};
   auto reach=[&](int i,int j){return max(Lw[i],Lw[j]-1)<=min(Rw[i],Rw[j]-1);};
   if(bb==betas[0])show("raw link value",[&](int i,int j){return reach(i,j)?w[i][j]:-1e9;});
   show("path marginal",[&](int i,int j){return Pm[i][j];});
   // expected number of arcs with marginal above a threshold
   {messages(1e-9);double v=0;for(auto[a,b]:pr){double u=0;for(int k=1;k<=N;k++){v+=X[b][k]*(1-u);u+=X[a][k];}}printf("   expected violated pairs %.1f of %zu\n",v,pr.size());}int c1=0,c2=0,c3=0;for(auto&r:Pm)for(double x:r)c1+=x>.1,c2+=x>.01,c3+=x>.001;printf("   arcs per agent with marginal >.1 %.1f  >.01 %.1f  >.001 %.1f\n",double(c1)/N,double(c2)/N,double(c3)/N);}
  double err=0;for(double x:gr)err+=fabs(x);double h=maxpath(0);hard=min(hard,h);printf("beta %.0f: %d steps, %d evals, smooth +%.3f hard +%.3f sum|visits-1| %.2f  %.1fs\n",bb,it,evals,f-refsum,h-refsum,err,secs()-t0);fflush(stdout);
 }
 vector<int> path;double h=maxpath(&path);hard=min(hard,h);map<int,int> cnt;for(int x:path)cnt[x]++;int miss=N-cnt.size();
 printf("bound: %.3f link units above the best route = %.4f points; relaxed path misses %d agents\n",hard-refsum,(hard-refsum)*unit*100*exp(F0)/up,miss);
}
