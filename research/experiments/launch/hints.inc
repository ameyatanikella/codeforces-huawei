// A short list of rotations is refreshed in the live schedule. It
// estimates each proposed arc from all three broken and newly made
// connections, discounting one unfinished connection when appropriate.
struct Prospects{
 struct Triple{short v,n;float key;};
 Triple first[505][6];int cnt[505];
 int choose=5,range=3,div=8,spread=12;
 double rebate=.65,scatter=.13;
 void assess(const State&s,int u,double price,RNG&r){
  int i=s.pos[u]+1,y=i==N?N:s.p[i];
  auto *a=first[u];
  int n=0;
  double slope=.001*s.invQG,alpha=INV_B*price,scale=.001+38.*s.invQG;
  unsigned noise=r.next();
  auto cost=[&](uint32_t g){return (g&524287)*slope-(g>>19)*.000002;};
  auto seam=[&](int u,int v,uint32_t g){
   return (u==N?0.:res[u])+(v==N?0.:bid[v])-cost(g);
  };
  for(int z=0;z<min(PREFN[u],spread);z++){
   int v=PREF[24*u+z]&65535,j=s.pos[v],x=j?s.p[j-1]:N;
   if(i==j||i==j+1)continue;
   bool near=WindowPenalty::distance(v,i-(i>j))<=8,far=WindowPenalty::distance(u,j-(i<j))<=8;
   if(!near&&!far)continue;
   ll p=s.PP[j]-s.PP[i],o=s.PO[j]-s.PO[i];
   auto fix=junction[u][v],drop=junction[u][y]+junction[x][v];
   double h=-10;int id=-1;
   for(int dir=0;dir<2;dir++)if(dir?near:far){
    int sign=dir?1:-1;
    for(int d=1;d<=range;d++){
     int k=(dir?j:i)+sign*d;
     if(k<0||k>N||k==i||k==j)break;
     int m=k?s.p[k-1]:N,q=k==N?N:s.p[k];
     auto link1=junction[x][q],link2=junction[m][y];
     ll bill=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*o;
     double f=cost(fix+link1+link2)-cost(drop+junction[m][q])-bill*alpha;
     double credit=rebate*max({0.,seam(x,q,link1),seam(m,y,link2)});
     double gain=f+credit-.024*scale*(d-1);
     if(gain>h)h=gain,id=d*sign;
    }
   }
   h+=scatter*scale*shock[(noise+z)&65535];
   if(n==6&&a[5].key>=h)continue;
   int j0=n<6?n++:5;
   while(j0&&a[j0-1].key<h){a[j0]=a[j0-1];j0--;}
   a[j0]={(short)v,(short)id,(float)h};
  }
  cnt[u]=n;
 }
 bool proposeOne(const State&s,RNG&r,Move&m){
  int u=r.range(N);
  if(na&&r.range(4)==0)u=active[r.range(na)];
  if(!cnt[u])return false;
  auto t=first[u][r.range(1+r.range(cnt[u]))];
  int i=s.pos[u]+1,j=s.pos[t.v],k=(t.n>0?j:i)+t.n;
  if(i==j||k<0||k>N||(i>j&&(k<=j||k>=i)))return false;
  m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
  deltaBlock(s,m);return true;
 }
 void setup(){
  choose=atoi(envs("CHOOSE","5"));range=atoi(envs("RANGE","3"));
  div=atoi(envs("DIV","8"));spread=atoi(envs("SPREAD","12"));
  scatter=atof(envs("SCATTER",".13"));rebate=atof(envs("CREDIT",".65"));
 }
} prospects;
