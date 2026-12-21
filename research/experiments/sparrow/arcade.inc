// A rotation reconnects three cuts. Seed two of the three new links
// from candidate lists, or complete a fragment used by an earlier route.
struct Arcade{
 int mode=0,phase=0;
 int fill(const State&s,int g,Chronicle::Trio*out,int base,int depth){
  if((mode&512)&&!chronicle.active)return base;
  if((mode&1024)&&depth!=prevDepth)return base;
  int count=base;
  if(mode&256)count=base=0;
  const int u=s.p[g-1],v=s.p[g];
  const int lim=mode&64?4:mode&128?1:2;
  const int preview=mode&2048?1:lim;
  auto put=[&](int i,int j,int k){
   if(count>=90||i==j||i==j+1||k<0||k>N)return;
   if(!(i<j?(k<i||k>j):(k>j&&k<i)))return;
   if(mode&4096){
    int l=min(i,min(j,k)),h=max(i,max(j,k)),m=i+j+k-h-l;
    if(min(h-m,m-l)>18)return;
   }
   out[count++]={i,j,k};
  };
  auto to=[&](int a,int k){return PREF[a*24+k]&65535;};
  int n=min(lim,PREFN[u]),m=min(lim,nr[v]);
  if(mode&1)for(int i=0;i<n;i++)for(int j=0;j<m;j++)
   put(g,s.pos[to(u,i)],s.pos[invQ[v][j]]+1);
  if(mode&2){
   for(int i=0;i<n;i++){
    int j=s.pos[to(u,i)];
    if(!j||j==g)continue;
    int x=s.p[j-1],f=min(preview,PREFN[x]);
    for(int t=0;t<f;t++)put(g,j,s.pos[to(x,t)]);
   }
   for(int i=0;i<m;i++){
    int j=s.pos[invQ[v][i]]+1;
    if(j==N||j==g)continue;
    int y=s.p[j],f=min(preview,nr[y]);
    for(int t=0;t<f;t++)put(j,g,s.pos[invQ[y][t]]+1);
   }
  }
  if(mode&4){
   for(int i=0;i<n;i++){
    int b=to(u,i);
    put(g,s.pos[b],s.pos[b]+coalFwd[b]);put(g,s.pos[b],g-coalBwd[u]);
   }
   for(int i=0;i<m;i++){
    int a=invQ[v][i];
    put(s.pos[a]+1,g,g+coalFwd[v]);put(s.pos[a]+1,g,s.pos[a]+1-coalBwd[a]);
   }
  }
  if((mode&56)&&recent.count>=4){
   if(++phase>=recent.count)phase=0;
   int amax=0,bmax=0;
   for(int z=0;z<recent.count;z++){
    int h=(z+phase)%recent.count;
    int a=chronicle.parent[v][h],b=recent.next[u][h];
    if(a==u||b==v)continue;
    if(b>=0&&bmax<lim){
     int j=s.pos[b];++bmax;
     if(j){
      int x=s.p[j-1],d=recent.next[x][h];
      if(mode&8)put(g,j,d<0?N:s.pos[d]);
      if(mode&16)for(int t=0;t<min(preview,PREFN[x]);t++)put(g,j,s.pos[to(x,t)]);
     }
     if(mode&32)for(int t=0;t<m;t++)put(g,j,s.pos[invQ[v][t]]+1);
    }
    if(a>=0&&amax<lim){
     int i=s.pos[a]+1;++amax;
     if(i<N){
      int y=s.p[i],d=chronicle.parent[y][h];
      if(mode&8)put(i,g,d<0?0:s.pos[d]+1);
      if(mode&16)for(int t=0;t<min(preview,nr[y]);t++)put(i,g,s.pos[invQ[y][t]]+1);
     }
     if(mode&32)for(int t=0;t<n;t++)put(i,g,s.pos[to(u,t)]);
    }
    if(amax==lim&&bmax==lim)break;
   }
  }
  return count;
 }
} arcade;
