// Rank the directed edges by the scarcity of alternatives on both sides.
static int list2[505][32],ns[505],kind;
static void initTwo(const State&s){
 kind=atoi(envs("KIND","0"));
 static double w[505][505];
 double row[505]={},col[505]={};
 for(int i=0;i<N;++i)for(int j=0;j<N;++j)
  w[i][j]=canBeAdj(i,j)?s.invQG*sv(i,j)-.002*rv(i,j):-1e5;
 for(int k=0;k<4;++k)for(int i=0;i<N;++i){
  double best=-1e4,next=best;
  for(int j=0;j<N;++j){
   double z=k%2?w[j][i]-row[j]:w[i][j]-col[j];
   if(z>best)next=best,best=z;
   else if(z>next)next=z;
  }
  (k%2?col:row)[i]=next<-100?0:.65*next;
 }
 for(int i=0;i<2*N;++i){
  pair<double,int>p[505]; int n=0,u=i%N;
  for(int j=0;j<N;++j){
   int a=i<N?u:j,b=i<N?j:u;
   if(w[a][b]<-100)continue;
   p[n++]={-w[a][b]+(kind&1?0:(i<N?col[b]:row[a])),j};
  }
  int h=min(n,16);
  partial_sort(p,p+h,p+n);
  if(i<N)ns[u]=h;else list2[u][31]=h;
  if(i>=N)h=min(h,15),list2[u][31]=h;
  for(int j=0;j<h;++j)list2[u][j+(i<N?0:16)]=p[j].second;
 }
}
// Fix the join between two cuts. The third cut may be on either side.
static inline bool twoSide(const State&s,RNG&rng,Move&m,int width,double price,double invT){
 uint64_t r=rng.next();
 int x=s.p[rng.range(N)];
 if((r&3)==0&&BADN)x=BADA[rng.range(BADN)];
 int a=s.pos[x]+1,b;
 if((r&4)&&recent.count>3&&!(r&8)){
  int v=recent.next[x][rng.range(recent.count)];
  if(v<0)return false;
  b=s.pos[v];
 }else{
  bool rev=r&16;
  int n=rev?list2[x][31]:ns[x];if(!n)return false;
  int y=list2[x][16*rev+rng.range(1+rng.range(n))];
  if(rev)b=a-1,a=s.pos[y]+1;else b=s.pos[y];
 }
 if(a==b)return false;
 const int l=min(a,b),h=max(a,b);
 if(a>b&&h-l<2)return false;
 int t=-1;double best=-1e90;
 int z=1;
 int len=a>b?min(width,h-l-1):width;
 for(int i=0;i<2*len;++i){
  if(!(i&1))z=i/2+1;
  int c=(i&1)?(a<b?a-z:a-z):(b+z);
  if(c<0||c>N)continue;
  if(a>b&&(i&1)&&c<=b+len)continue;
  Move p;
  p.a=min(l,c);p.b=clamp(c,l,h);p.c=max(h,c)-1;
  deltaBlock(s,p);
  double v=deltaF(s,p,1,price);
  if(kind&2) v+=(rng.uni()-.5)*2.5/invT;
  if(v>best){
   if((kind&4)&&!feasibleBlock(s,p))continue;
   best=v;t=i;m=p;
  }
 }
 return t>=0;
}
