// Parents are successor permutations with N closing each path.
// Each cycle of A^-1 B must be inherited as a whole. Choosing an odd
// number of even cycles changes sign, making a single tour impossible.
static int weave(State&s,const State&other,int limit,double stop){
 int a[505],b[505],inv[505],id[505]={},par[505]={},n=0;
 auto arcs=[](const State&t,int*f){
  int u=N;
  for(int v:t.p)f[u]=v,u=v;
  f[u]=N;
 };
 arcs(s,a);arcs(other,b);
 for(int u=0;u<=N;u++)inv[a[u]]=u;
 for(int u=0;u<=N;u++)if(!id[u]&&a[u]!=b[u]){
  ++n;par[n]=1;
  for(int x=u;!id[x];x=inv[b[x]])id[x]=n,par[n]^=1;
 }
 if(n<=1)return 0;
 int used=min(n,limit),bit[505]={},sign=0;
 for(int j=1;j<=used;j++){
  bit[j]=1<<(j-1);if(par[j])sign|=bit[j];
 }
 // Add only feasible children. Distinct successors are guaranteed,
 // connectivity, time windows and precedences are checked separately.
 int p[505],pos[505],child[505];double top=s.F();bool found=false;
 for(int u=0;u<=N;u++)id[u]=bit[id[u]];
 for(int mask=1;mask<(1<<used)-(n==used);mask++){
  if(!(mask&31)&&elapsed()>stop)break;
  if(__builtin_parity(unsigned(mask&sign)))continue;
  int u=N,k=0;
  for(;k<N;++k){
   u=(mask&id[u])?b[u]:a[u];
   if(u==N||k<lo[u]||k>hi[u])break;
   p[k]=u;pos[u]=k;
  }
  if(k<N)continue;
  ll cost=0,ctx=L0;int G=0,E=0;
  for(k=0;k<N;++k){
   u=p[k];bool bad=false;
   for(int v:pred[u])if(pos[v]>k){bad=true;break;}
   if(bad)break;
   cost+=ctx*PIN[u]+O[u]*POUT[u];ctx+=O[u];
   if(k){
    uint32_t e=sr(p[k-1],u);
    G+=e&131071;E+=e>>17;
   }
  }
  if(k<N||cost>B)continue;
  double f=logq(.001*G)-cost*INV_B-E*2.e-6;
  if(f>top+1.e-12)top=f,copy(p,p+N,child),found=true;
 }
 if(found){s.init(vector<int>(child,child+N));offerBest(s);}
 return found;
}
