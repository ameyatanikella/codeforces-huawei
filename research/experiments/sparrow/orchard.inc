// A path completed with one dummy vertex is a perfect assignment.
// Alternate target edges and inverse current edges. The resulting cycles
// change both endpoints in balance. Briefly favor one such cycle during
// the walk and let normal feasibility checks decide how to install it.
struct Orchard{
 RNG rnd{2049166519};
 int mode=0;
 void setup(){mode=atoi(envs("MODE","0"));}
 ll bursts=0,found=0,arcs=0,hits=0,total=0,checks=0;
 double shift=0;
 void show(long it,long ac){
  fprintf(stderr,"orchard %d %ld %ld %lld %lld %lld %lld %lld %lld %.6f\n",mode,it,ac,bursts,found,arcs,hits,total,checks,shift);
 }
 struct Save{int a,b;float old;} saved[1010];
 int count=0;
 void reset(const State&s){
  for(int i=0;i<count;i++){
   auto z=saved[i];
   if((i&1)==0)hits+=s.at(s.pos[z.a]+1)==z.b;
   relief.rebate[z.a][z.b]=z.old;
  }
  count=0;
 }
 void set(int x,int y,double delta){
  auto &h=relief.rebate[x][y];
  saved[count++]={x,y,h};h+=float(delta);
 }
 void start(const State&s,double f){
  reset(s);
  if(!relief.strength||f<(mode&128?.50:.13)||f>=(mode&256?.73:.924)||recent.count<3)return;
  int from[505],to[505],src[505],tag[505];
  for(int i=0;i<N;i++){
   int u=s.p[i],v=i+1==N?N:s.p[i+1];from[u]=v;src[v]=u;
  }
  from[N]=s.p[0];src[s.p[0]]=N;
  int col=rnd.range(recent.count);
  bool full=!(mode&2)&&!BEST.p.empty()&&((mode&1)||rnd.range(2));
  int first=N*(N+1)/2;
  for(int i=0;i<N;i++){
   int u=full?BEST.p[i]:i;
   int v=full?BEST.at(i+1):recent.next[u][col];
   to[u]=v<0?N:v;first-=to[u];
  }
  to[N]=first;
  if(mode&65536){
   int seen[505]{};
   for(int i=0;i<=N;i++)if(to[i]<0||to[i]>N||seen[to[i]]++||src[from[i]]!=i)abort();
   ++checks;
  }
  ++bursts;
  int g=-1,n=0,dis=0;double high=-1e100;
  fill_n(tag,N+1,-1);
  for(int i=0;i<=N;i++){
   if(tag[i]>=0||from[i]==to[i])continue;
   int x=i,m=0;double v=0;
   do{
    int a=to[x],b=from[x];tag[x]=n;m++;
    auto link=[&](int h){
     unsigned e=junction[x][h];return (e&524287)*s.invQG*.001-(e>>19)*.000002;
    };
    v+=link(a)-link(b);
    x=src[a];
   }while(x!=i);
   dis+=m;
   double k=(mode&4?0.:v/(scal*sqrt(double(m))))+.3*shock[rnd.next()&65535];
   k+=(mode&8?.26:mode&16?-.34:.0)*log(double(m));
   if(k>high)high=k,g=n;
   n++;
  }
  if(g<0)return;
  total+=dis;
  double bump=(mode&32?.044:mode&64?.21:.105)*scal;
  if(mode&2048)bump*=-1.;
  if(mode&4096)bump=0;
  int q=0;
  for(int u=0;u<N;u++){
   int a=to[u],b=from[u];
   if(a==N||b==N||a==b)continue;
   if(!(mode&512)&&tag[u]!=g)continue;
   // The rest of the cycle remains eligible even if one of these
   // links cannot be installed in a legal permutation.
   set(u,a,bump);set(u,b,mode&1024?-bump:0.);
   q++;
  }
  found+=q>0;arcs+=q;shift+=bump*q;
  if((mode&65536)&&(count>2*N||q>dis))abort();
 }
} orchard;
