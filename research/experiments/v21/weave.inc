// A two-parent grid path. Each label has placed the union of two prefixes.
// At a collision, consume duplicate prefixes and keep a single state.
// The last agent is sufficient to account for the next link; tokens depend
// only on the union. Precedence is automatic for two topological parents.
static void weave(State&s,const State&other,double end){
 const auto &A=s.p,&D=other.p;
 int n=N+1;
 static double dp[505][505][2];
 static int pre[505][505][2];
 static ll tokens[505][505];
 static short size[505][505];
 for(int i=0;i<=N;i++){
  ll sum=s.PO[i];int cnt=i;
  for(int j=0;j<=N;j++){
   dp[i][j][0]=dp[i][j][1]=-1e40;
   tokens[i][j]=sum+L0;size[i][j]=cnt;
   if(j<N&&s.pos[D[j]]>=i){sum+=O[D[j]];++cnt;}
  }
 }
 dp[0][0][0]=0;
 int bestI=0,bestJ=0,bestK=0;double best=-1e35;
 for(int i=0;i<=N;++i){
  if((i&31)==0&&elapsed()>end)return;
  for(int j=0;j<=N;j++){
   if(max(dp[i][j][0],dp[i][j][1])<-1e30)continue;
   // Allow skipping either parent's already-placed next job but keep last ID.
   // Instead of duplicating skip transitions, canonicalize after appending:
   // the parent index just consumed stays put until the next transition.
   int a=i,b=j;
   while(a<N&&other.pos[A[a]]<j)++a;
   while(b<N&&s.pos[D[b]]<i)++b;
   int k=size[i][j];
   for(int q=0;q<2;q++){
    double v=dp[i][j][q];if(v<-1e30)continue;
    if(k==N){if(v>best)best=v,bestI=i,bestJ=j,bestK=q;continue;}
    int u=q?D[j-1]:(i?A[i-1]:-1);
    for(int x=0;x<2;x++){
     int y=x?D[b]:A[a];if(k<lo[y]||k>hi[y])continue;
     double t=v+s.invQG*sv(u,y)-.002*rv(u,y)-tokens[i][j]*PIN[y]*INV_B;
     int l=a+(x==0),h=b+x;
     if(t>dp[l][h][x])dp[l][h][x]=t,pre[l][h][x]=i*1024+j*2+q;
    }
   }
  }
 }
 if(best<-1e30)return;
 vector<int>r(N);
 for(int i=bestI,j=bestJ,q=bestK,k=N-1;k>=0;--k){
  r[k]=q?D[j-1]:A[i-1];
  int v=pre[i][j][q];i=v>>10;j=v/2%512;q=v&1;
 }
 considerRoute(s,r);
}
