inject('struct Band{', '''// Linear tangent suffix scores upper-bound the actual concave utility.
// Enumerate only completions that can beat the incumbent. The leaf check
// uses the exact budget and score, even when the best tangent is infeasible.
static void slide(State&s,int l,int n,double stop){
 if(n<2||elapsed()>=stop||Qsum+s.G<=0.)return;
 static double dp[2048][12];
 static int use[2048];
 static ll ctx[2048];
 int a[12],pre[12]={},pos[12]={},all=(1<<n)-1;
 double arc[12][12],ref=0.;
 for(int i=0;i<n;i++){
  int v=a[i]=s.p[l+i];
  for(int x:pred[v])if(s.pos[x]>=l)pre[i]|=1<<(s.pos[x]-l);
  for(int k=0;k<n;k++)if(lo[v]<=l+k&&l+k<=hi[v])pos[k]|=1<<i;
 }
 double inv=1./(Qsum+s.G);
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
  int u=i==n?s.at(l-1):a[i],v=j==n?s.at(l+n):a[j];
  arc[i][j]=inv*sv(u,v)-.002*rv(u,v);
 }
 for(int i=0;i<n;i++)ref+=arc[i?i-1:n][i]-(s.PO[l+i]-s.PO[l])*PIN[a[i]]*INV_B;
 ref+=arc[n-1][n];
 for(int b=1;b<=all;b++)ctx[b]=ctx[b&(b-1)]+O[a[__builtin_ctz(b)]];
 for(int i=0;i<n;i++)dp[all][i]=arc[i][n];
 for(int m=all-1;m>=0;m--){
  int bits=pos[__builtin_popcount(m)]&~m;
  int ok=0;
  double z[12];
  while(bits){
   int i=__builtin_ctz(bits);bits&=bits-1;
   if(pre[i]&~m)continue;
   ok|=1<<i;
   z[i]=dp[m|1<<i][i]-ctx[m]*PIN[a[i]]*INV_B;
  }
  use[m]=ok;
  for(int b=m?m:1<<n;b;b&=b-1){
   int i=__builtin_ctz(b);double r=-1e30;
   for(int w=ok;w;w&=w-1){
    int j=__builtin_ctz(w);
    r=max(r,z[j]+arc[i][j]);
   }
   dp[m][i]=r;
  }
 }
 if(dp[0][n]<=ref+1e-13)return;
 auto p=s.p;int check=0;
 double f=s.F(),best=f;
 auto search=[&](auto&&self,int m,int i,double delta)->void{
  if(delta+dp[m][i]<=best-f+1e-13||(!(++check&255)&&elapsed()>stop))return;
  if(m==all){
   if(fullCost(p)<=B&&scoreF(p)>best+1e-12)best=scoreF(p),s.init(p),offerBest(s);
   return;
  }
  for(int b=use[m];b;b&=b-1){
   int j=__builtin_ctz(b);
   p[l+__builtin_popcount(m)]=a[j];
   self(self,m|1<<j,j,delta+arc[i][j]-ctx[m]*PIN[a[j]]*INV_B);
  }
 };
 search(search,0,n,-ref);
}
static void sweep(State&s,double stop,int n){
 n=min(n,N);
 for(int l=0;l<N&&elapsed()<stop;l+=max(1,n/2)){
  slide(s,min(l,N-n),n,stop);
  if(l+n>=N)break;
 }
}''')
change('  polish(s,TL*0.994);','''  if(!BEST.p.empty())sweep(s,TL*.991,10);
  polish(s,TL*0.994);''')
