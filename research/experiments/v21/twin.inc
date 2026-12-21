// A DP layer is a union of prefixes, with one label for each possible last side.
// Time reversal interchanges output and input price in every ordered pair.
// q=0 places the first unconsumed vertex of A; q=1 does the same for D.
static void twin(State&s,const State&alt,bool rev,double stop,int width,double cw){
 static double dp[505][505][2];
 static int pre[505][505][2];
 int A[505],D[505],ia[505],ib[505];
 for(int i=0;i<N;++i){
  int j=rev?N-1-i:i;
  A[i]=s.p[j];D[i]=alt.p[j];
  ia[A[i]]=ib[D[i]]=i;
 }
 // Row i uses prefix A[0..i) plus the first r indices of D which lie beyond it.
 // For speed, tokens and sizes in the band are reconstructed from the diagonal.
 ll tok[505]={};int cnt[505]={};
 auto &out=rev?PIN:O;auto &in=rev?O:PIN;
 int bestI=0,bestJ=0,bestK=0;double best=-1e35;
 constexpr double bad=-1e50;
 for(int i=0;i<=N;i++){
  for(int j=max(0,i-width);j<=min(N,i+width);++j)dp[i][j][0]=dp[i][j][1]=bad;
 }
 dp[0][0][0]=0;
 for(int i=0;i<=N;++i){
  if((i&31)==0&&elapsed()>stop)return;
  int from=max(0,i-width),to=min(N,i+width);
  if(i){
   int u=A[i-1],z=ib[u];
   for(int j=0;j<=z;++j)tok[j]+=out[u],++cnt[j];
  }else for(int j=0;j<N;++j)tok[j+1]=tok[j]+out[D[j]],cnt[j+1]=j+1;
  for(int j=from;j<=to;++j){
   if(max(dp[i][j][0],dp[i][j][1])<-1e30)continue;
   int a=i,b=j;
   while(a<N&&ib[A[a]]<j)++a;
   while(b<N&&ia[D[b]]<i)++b;
   int k=cnt[j];
   for(int q=0;q<2;q++){
    double v=dp[i][j][q];if(v<-1e30)continue;
    if(k==N){if(v>best)best=v,bestI=i,bestJ=j,bestK=q;continue;}
    int u=q?D[j-1]:(i?A[i-1]:-1);
    for(int x=0;x<2;x++){
     int y=x?D[b]:A[a],hpos=rev?N-1-k:k;
     if(hpos<lo[y]||hpos>hi[y])continue;
     int l=a+(x==0),h=b+x;
     if(abs(l-h)>width)continue;
     auto e=rev?sr(y,u):sr(u,y);
     double t=v+s.invQG*.001*int(e&131071)-.000002*int(e>>17)-tok[j]*in[y]*(cw*INV_B);
     if(t>dp[l][h][x])dp[l][h][x]=t,pre[l][h][x]=i*1024+j*2+q;
     if(A[a]==D[b])break;
    }
   }
  }
 }
 if(best<-1e30)return;
 vector<int>r(N);
 for(int i=bestI,j=bestJ,q=bestK,k=N-1;k>=0;--k){
  r[rev?N-1-k:k]=q?D[j-1]:A[i-1];
  int v=pre[i][j][q];i=v>>10;j=v/2%512;q=v&1;
 }
 if(fullCost(r)<=B&&scoreF(r)>s.F()&&validOrder(r))s.init(r),offerBest(s);
}
