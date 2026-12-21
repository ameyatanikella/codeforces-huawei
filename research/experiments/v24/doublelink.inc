// Score rotations with two high-priority arcs. The third cut is the
// position of the next desired successor or a predecessor of the old head.
static int paths,farReach;
static inline bool doubleLink(const State&s,RNG&r,Move&m){
 uint64_t u0=r.next();
 int u=(BADN&&!(u0&3))?BADA[r.range(BADN)]:r.range(N),i=s.pos[u]+1;
 if(i>=N||!PREFN[u])return false;
 int v=tableQ[u][u0>>38&31]&65535,j=s.pos[v];
 if(j<1||j==i||j==i-1)return false;
 int x=s.p[i],y=s.p[j-1],limit=min(12,nr[x]),z=0;
 double top=-1e18;
 for(int t=0;t<paths;++t){
  uint64_t b=r.next();
  int k;
  if(b&1){
   if(!PREFN[y])continue;
   k=s.pos[tableQ[y][b>>33&31]&65535];
  }else{
   if(!limit)continue;
   k=s.pos[invQ[x][r.range(limit)]]+1;
  }
  if(i<j?(k>=i&&k<=j):(k<=j||k>=i))continue;
  int a=min({i,j,k}),c=max({i,j,k}),h=i+j+k-a-c;
  if(min(h-a,c-h)>farReach)continue;
  int v1=s.p[a],v2=s.p[h];
  if(WindowPenalty::distance(v1,a+c-h)>8||WindowPenalty::distance(v2,a)>8)continue;
  int p=k?s.p[k-1]:N,q=k==N?N:s.p[k];
  int u1=merit[y][q]+merit[p][x]-merit[p][q];
  ll cost=(s.PO[c]-s.PO[h])*(s.PP[h]-s.PP[a])-(s.PP[c]-s.PP[h])*(s.PO[h]-s.PO[a]);
  double f=u1-cost*edgeScale;
  if(f>top)top=f,m.a=a,m.c=c-1,m.b=h,z=1;
 }
 if(!z)return false;
 deltaBlock(s,m);return true;
}
