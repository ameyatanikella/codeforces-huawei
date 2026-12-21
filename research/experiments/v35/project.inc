// Project a relaxed route to the legal domain. A DP edge is either a
// singleton left in place or a rotation followed by one untouched agent.
// That separator makes every changed arc belong to just one DP edge.
// Charge exactly the reversed token pairs and use one common gain slope.
// Rebuild and rescore the winner before publishing any improvement.
static int projections,paths,records;
static double valueP;
static bool project(const State&s,int width,double stop){
 if(s.F()<BEST_F-.0001)return false;
 int next[506],left[505],right[505],sep[506],prev[506],turn[506];
 double dp[507];
 int n=N;next[n]=n;
 for(int i=n-1;i>=0;--i){
  int u=s.p[i];
  left[i]=i-lo[u];right[i]=hi[u]-i;
  next[i]=(left[i]<0||right[i]<0)?i:next[i+1];
 }
 if(next[0]==n)return false;
 ++projections;
 fill_n(dp,n+2,-1e8);dp[0]=0;
 for(int l=0;l<n;l++){
  if((l&31)==0&&elapsed()>=stop)return false;
  if(dp[l]<-1e6)continue;
  int bad=next[l];
  if(bad>l&&dp[l]>dp[l+1])dp[l+1]=dp[l],prev[l+1]=l,turn[l+1]=0;
  if(bad>=n||bad-l>=width)continue;
  // For [l,b) [b,r), growing r only makes the two window tests
  // harder. The same monotonicity holds for crossing precedence arcs.
  int hiR=n;
  for(int b=l+1;b<min(n,l+width);b++){
   hiR=min(hiR,right[b-1]);
   if(hiR<=0)break;
   int end=min({l+width,n,hiR+b});
   if(end<=bad)continue;
   for(int r=b+1;r<=end;r++){
    if(left[r-1]<b-l)break;
    if(r<=bad||(r<n&&next[r]==r))continue;
    Move h{0,l,b,r-1};deltaBlock(s,h);
    double z=dp[l]+h.dGi*.001*s.invQG-h.dEi*2e-6-h.dC*INV_B;
    if(z<=dp[r+1])continue;
    if(!precedenceBlock(s,h))break;
    dp[r+1]=z;prev[r+1]=l;turn[r+1]=b;
   }
  }
 }
 int t=dp[n+1]>dp[n]?n+1:n;
 if(dp[t]<-1e6)return false;
 paths++;
 if(s.F()+dp[t]<=BEST_F+1e-12)return false;
 auto q=s.p;
 while(t){
  int l=prev[t];
  if(turn[t])rotate(q.begin()+l,q.begin()+turn[t],q.begin()+t-1);
  t=l;
 }
 State result;result.init(q);
 if(result.cost>B||result.F()<=BEST_F+1e-12||!validOrder(q))return false;
 ++records;valueP+=(exp(result.F())-exp(BEST_F))*100/U;
 offerBest(result);
 return true;
}
