// Conditional interaction bill of requiring u directly before v.
// Other agents can choose either side independently. A mandatory
// relation to either endpoint forces the same side for both.
struct Freight{
 CONF
 struct Pair{
  ll o,p;
  Pair operator+(Pair t)const{return {o+t.o,p+t.p};}
  Pair operator-(Pair t)const{return {o-t.o,p-t.p};}
  ll cross(Pair t)const{return o*t.p-p*t.o;}
 } f[505],base[506],before[505][506],after[505][506];
 int ix[505];signed char side[505][505];
 vector<int> relevant[505];
 ll single[505];
 double charge[505][505];
 ll cut(Pair t,int u,int v=-1){
  int a=0,b=N;
  while(a<b){
   int m=(a+b)>>1;
   if(f[ix[m]].cross(t)<=0)a=m+1;
   else b=m;
  }
  ll c=t.p*base[a].o+t.o*(base[N].p-base[a].p);
  if(mode&2){
   auto mandatory=[&](int i){
    return (before[i][N]-before[i][a]).cross(t)+t.cross(after[i][a]);
   };
   c+=mandatory(u);
   if(v>=0){
    c+=mandatory(v);
    if(relevant[u].size()>relevant[v].size())swap(u,v);
    for(int x:relevant[u])if(side[v][x]){
     if(side[u][x]!=side[v][x])return (1LL<<60);
     c-=max(0LL,side[u][x]*f[x].cross(t));
    }
   }
  }
  return c;
 }
 void init(){
  START
  if(!(mode&3))return;
  for(int i=0;i<N;i++)ix[i]=i,f[i]={O[i],PIN[i]};
  sort(ix,ix+N,[&](int u,int v){
   int a=!(f[u].o||f[u].p),b=!(f[v].o||f[v].p);
   if(a!=b)return a>b;
   return f[u].cross(f[v])<0;
  });
  for(int k=0;k<N;k++)base[k+1]=base[k]+f[ix[k]];
  for(int u=0;u<N;u++){
   if(mode&2)for(int k=0;k<N;k++){
    int x=ix[k],w=0;
    if(x!=u){
     if(isAnc(u,x)||hi[x]<=lo[u])w=1;
     else if(isAnc(x,u)||hi[u]<=lo[x])w=-1;
    }
    side[u][x]=w;
    if(w)relevant[u].push_back(x);
    before[u][k+1]=before[u][k]+(w==1?f[x]:Pair{0,0});
    after[u][k+1]=after[u][k]+(w==-1?f[x]:Pair{0,0});
   }
   single[u]=cut(f[u],u);
  }
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(u==v||tax[u][v]>1e3||!canBeAdj(u,v))continue;
   ll join=cut(f[u]+f[v],u,v);
   if(join==(1LL<<60)){tax[u][v]=1e5;continue;}
   ll d=join-single[u]-single[v];
   if(!(mode&2)||side[u][v]!=-1)d+=max(0LL,f[u].cross(f[v]));
   VERIFY
   double q=max(d,0LL)*INV_B;
   charge[u][v]=q;
   if(!(mode&32))tax[u][v]=((mode&4)?0.:(mode&8)?.80:.45)*tax[u][v]+((mode&16)?1.58:(mode&8)?.29:.79)*q;
  }
  STOP
 }
} freight;
