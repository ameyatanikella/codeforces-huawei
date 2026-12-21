// Maximize the tangent score of a set of separated rotations which
// collectively makes the order feasible. An interval changes the internal
// token bill and three joins. A single untouched agent between intervals
// guarantees separate joins, even when that agent borders both intervals.
static bool project(const State&s,int maxD,double mu){
 if(s.F()<=BEST_F-0.002)return false;
 const double neg=-1.e50;
 double dp[506];fill_n(dp,N+1,neg);dp[0]=0;
 int start[506],middle[506]={},left[506],right[506];
 int err[506]={};
 for(int i=0;i<N;i++)err[i+1]=err[i]+(lo[s.p[i]]>i||hi[s.p[i]]<i);
 if(!err[N])return false;
 // For a shift of d, remember how far it can extend before hitting a
 // time window. left[d][i] and right[d][i] are half-open limits.
 short L[9][506],H[9][506];
 for(int d=1;d<=maxD;d++){
  L[d][0]=0;H[d][N]=N;
  for(int i=0;i<N;i++){
   int j=N-i-1;
   L[d][i+1]=WindowPenalty::distance(s.p[i],i+d)?i+1:L[d][i];
   H[d][j]=WindowPenalty::distance(s.p[j],j-d)?j:H[d][j+1];
  }
 }
 int u=-1,v=N;
 for(int i=0;i<=N;i++){
  int k=N-i;
  if(i&&err[i]!=err[i-1])u=i-1;
  if(k<N&&err[k]!=err[k+1])v=k;
  left[i]=u;right[k]=v;
 }
 for(int t=0;t<=N;t++){
  if(t&&err[t]==err[t-1]&&dp[t-1]>dp[t])dp[t]=dp[t-1],middle[t]=0;
  auto update=[&](int a,int b,int c){
   if(a&&(err[a]!=err[a-1]||dp[a-1]==neg))return;
   Move m{0,a,b,c-1};deltaBlock(s,m);
   double f=dp[a?a-1:0]+m.dGi*.001*s.invQG-m.dEi*2e-6-mu*m.dC*INV_B;
   if(f>dp[c])dp[c]=f,start[c]=a,middle[c]=b;
  };
  // Pull a short block ending at t to the left. Its own window and
  // external predecessors bound where it may land.
  if(left[t]>=0)for(int d=1;d<=maxD&&d<t;d++){
   int j=t-d,l=L[d][j],h=min(j-1,left[t]);
   for(int i=j;i<t&&l<=h;i++){
    int x=s.p[i];l=max(l,lo[x]-i+j);h=min(h,hi[x]-i+j);
    for(int p:pred[x])if(s.pos[p]<j)l=max(l,s.pos[p]+1);
   }
   for(int a=l;a<=h;a++)update(a,j,t);
  }
  // Push a short block starting at t to the right. Its successor
  // positions give the corresponding upper limit.
  if(right[t]==N||(t&&(err[t]!=err[t-1]||dp[t-1]==neg)))continue;
  for(int d=1;d<=maxD&&t+d<N;d++){
   int j=t+d,l=max(j+1,right[t]+1),h=H[d][j];
   for(int i=t;i<j&&l<=h;i++){
    int x=s.p[i];l=max(l,lo[x]-i+j);h=min(h,hi[x]-i+j);
    for(int p:succ[x])if(s.pos[p]>=j)h=min(h,s.pos[p]);
   }
   for(int c=l;c<=h;c++)update(t,j,c);
  }
 }
 if(dp[N]==neg||(mu==1&&dp[N]+s.F()<=BEST_F))return false;
 auto p=s.p;
 for(int c=N;c>0;){
  if(!middle[c]){--c;continue;}
  int a=start[c];
  rotate(p.begin()+a,p.begin()+middle[c],p.begin()+c);
  c=a-1;
 }
 if(!validOrder(p)||fullCost(p)>B)return false;
 State out;out.init(p);
 if(out.F()<=BEST_F+1.e-12)return false;
 offerBest(out);return true;
}
