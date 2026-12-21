// At (a,q), unserved jobs form [a,n-q) and the latest job is a-1.
// Take a fresh suffix block from this interval before emitting a.
// Consecutive pulls can have different sizes and destinations.
struct Folding{
 static constexpr int M=160,H=48,K=16;
 struct Pick{
  Move m;
  int route[M],groups=0,taken=0,penalty=0;
  double upper=-1.e50,profit=0;
 };
 struct Step{int need,low,high;};
 Step bounds[H+1][K+1];
 unsigned char link[M+1][H+1];
 double dp[M+1][H+1];
 int span=atoi(envs("REGION","64")),size=atoi(envs("PULL","6")),reach=atoi(envs("MASS","16"));
 int kind=atoi(envs("FOCUS","5")),step=atoi(envs("PERIOD","8192"));
 int direction=atoi(envs("DIRECTION","2"));
 double temp=atof(envs("PERTURB",".36")),after=atof(envs("FIRST",".24")),until=atof(envs("LAST",".94"));
 long long calls=0,changed=0,multi=0,triple=0,records=0,total=0;
 static double noise(double heat,unsigned seed,int a,int b){
  return heat*shock[((seed^unsigned(a*519+b))*2654435769u)>>16];
 }
 bool solve(const State&s,const WindowPenalty&w,int l,int r,bool rev,double price,double pressure,
            double heat,unsigned seed,Pick&ans){
  int n=r-l,h=min(n-1,min(reach,H)),limit=min(size,K);
  if(n>M||h<0||!n||limit<=0)return false;
  int buf[M+2],*p=buf+1,L[M],R[M],pay[M],oldcost[M];
  ll oo[M+1]={},pp[M+1]={};
  auto rank=[&](int k){return rev?r-1-k:l+k;};
  for(int a=-1;a<=n;a++){
   int k=rank(a),u=p[a]=k>=0&&k<N?s.p[k]:N;
   if(a<0||a==n)continue;
   L[a]=rev?r-1-hi[u]:lo[u]-l;
   R[a]=rev?r-1-lo[u]:hi[u]-l;
   pay[a]=w.multiplier[u];oldcost[a]=w.D[k];
   oo[a+1]=oo[a]+(rev?PIN[u]:O[u]);pp[a+1]=pp[a]+(rev?O[u]:PIN[u]);
  }
  for(int t=1;t<=h;t++){
   int i=n-t,need=0,x=-M,y=M;
   for(int d=1;d<=min(t,limit);d++){
    int k=i+d-1,u=p[k];
    for(int v:rev?succ[u]:pred[u]){
     int at=rev?r-1-s.pos[v]:s.pos[v]-l;
     if(at<i)need=max(need,at+1);
    }
    x=max(x,L[k]-k);y=min(y,R[k]-k);
    bounds[t][d]={need,x,y};
   }
  }
  double unit=price*INV_B,slope=s.invQG*.001;
  auto value=[&](int i,int j){
   int x=p[i],y=p[j];if(rev)swap(x,y);
   unsigned e=junction[x][y];
   return (e&524287)*slope-(e>>19)*.000002+noise(heat,seed,x,y);
  };
  double base[M+1];
  for(int i=0;i<=n;i++)base[i]=value(i-1,i);
  fill_n(dp[0],h+1,-1.e50);
  dp[0][0]=0.;
  int best=0;
  for(int a=0;a<n;a++){
   int end=min(h,n-a-1);
   for(int t=0;t<=end;t++){
    int pos=a+t,miss=max(0,max(L[a]-pos,pos-R[a]));
    if(miss>8){dp[a+1][t]=-1.e50;continue;}
    double z=dp[a][t];int take=0,i=n-t;
    for(int d=1;d<=min(t,limit);d++){
     int q=t-d,j=i+d,shift=a+q-i;
     double f=dp[a][q];
     if(f< -1.e40)continue;
     auto b=bounds[t][d];
     if(b.need>a)break;
     if(shift<b.low-8||shift>b.high+8)continue;
     ll cost=(oo[j]-oo[i])*(pp[i]-pp[a])-(pp[j]-pp[i])*(oo[i]-oo[a]);
     f+=value(a-1,i)+value(j-1,a)-base[a]-base[i]-unit*cost;
     if(!w.freeAll){
      int delta=0;
      for(int k=i;k<j;k++)delta+=pay[k]*max(0,max(L[k]-k-shift,k+shift-R[k]))-oldcost[k];
      f-=pressure*delta;
     }
     if(f>z)z=f,take=d;
    }
    link[a+1][t]=take;
    dp[a+1][t]=z-pressure*(pay[a]*miss-oldcost[a]);
   }
   int t=n-a-1;
   if(t<=h){
    double f=dp[a+1][t]+value(a,n)-base[n];
    if(f>ans.upper)best=t,ans.upper=f;
   }
  }
  if(ans.upper< -1.e40)return false;
  ans.taken=best;
  int t=best;
  for(int a=n-t;a>0;){
   int d=link[a][t];--a;
   ans.route[rank(a+t)-l]=p[a];
   for(int k=0;k<d;k++)ans.route[rank(a+t-d+k)-l]=p[n-t+k];
   ans.groups+=d>0;t-=d;
  }
  auto&m=ans.m;m.a=l;m.c=r-1;
  ll vol=s.PO[l];int x=l?s.p[l-1]:N,y=x;
  for(int k=l;k<=r;k++){
   int u=k<N?s.p[k]:N,v=k==r?u:ans.route[k-l];
   unsigned z=junction[x][u],f=junction[y][v];
   m.dGi+=int(f&524287)-int(z&524287);m.dEi+=int(f>>19)-int(z>>19);
   if(k==r)break;
   m.dC+=vol*PIN[v]-s.PO[k]*PIN[u];
   ans.penalty+=w.multiplier[v]*WindowPenalty::distance(v,k)-w.D[k];
   x=u;y=v;vol+=O[v];
  }
  ans.profit=deltaF(s,m,1,price)-pressure*ans.penalty;
  return t==0;
 }
 static void apply(State&s,WindowPenalty&w,const Pick&ans){
  auto&m=ans.m;
  copy_n(ans.route,m.c-m.a+1,s.p.data()+m.a);s.rebuild(m.a,m.c);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();w.update(s,m,ans.penalty);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  ++calls;
  bool rev=direction==2?r.range(2):direction;
  int length=min(N,min(M,span)),l=r.range(N-length+1),h=l+length;
  if(BADN&&r.range(8)<kind){
   int i=s.pos[BADA[r.range(BADN)]]+1;
   if(rev)l=min(i,N-1),h=min(N,l+length);
   else h=i,l=max(0,h-length);
  }
  Pick pick;
  if(!solve(s,w,l,h,rev,price,pressure,temp/invT,r.next(),pick))return false;
  if(!pick.groups||pick.profit+coins[r.next()&4095]/invT<=0)return false;
  double before=BEST_F;
  apply(s,w,pick);++changed;multi+=pick.groups>1;triple+=pick.groups>2;total+=pick.taken;
  if(!w.total)offerBest(s);records+=BEST_F>before;
  return true;
 }
};
