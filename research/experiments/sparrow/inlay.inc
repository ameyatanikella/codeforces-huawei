// Price a future gap u->v by a concrete insertion. Enumerate blocks
// with head y that can go behind u at the current positions. The only
// edge cost still depending on v is the block's last outgoing link.
// Use a packed maximum for the value and the two block endpoints.
struct Inlay{
 CONF
 static constexpr int L=262144;
 alignas(64) int W[505][512],tab[505][512];
 double inv=0;
 DIAG
 void update(const State&s){
  if(!mode)return;
  START
  inv=256./scal;
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned e=junction[i][j];
   W[i][j]=int(((e&524287)*.001*s.invQG-(e>>19)*.000002)*inv);
  }
  for(int u=0;u<N;u++){
   int *dest=tab[u];fill_n(dest,N,0);
   int i=s.pos[u]+1;
   for(int r=0;r<min(PREFN[u],(mode&64)?12:6);r++){
    int y=PREF[u*24+r]&65535,j=s.pos[y];
    if(i==j||i==j+1)continue;
    int x=j?s.p[j-1]:N;
    int prev=0;
    for(int h=0;h<((mode&128)?6:4);h++){
     int len=h==3?coalFwd[y]:h+1;
     len=min(len,N-j);
     if(len<=prev)continue;
     prev=len;int k=j+len;
     if(i>j&&i<=k)continue;
     int z=s.p[k-1],w=k<N?s.p[k]:N;
     int slot=i-(i>j?len:0),bad=0;
     for(int a=j;a<k;a++){
      int d=s.p[a];bad+=WindowPenalty::distance(d,slot+a-j);
      if(bad>10)break;
     }
     if(bad>10)continue;
     ll charge=(s.PO[i]-s.PO[j])*(s.PP[k]-s.PP[j])-(s.PP[i]-s.PP[j])*(s.PO[k]-s.PO[j]);
     Move m;m.a=min(i,j);m.b=i>j?k:j;m.c=max(k,i)-1;
     if(!precedenceBlock(s,m))continue;
     double cost=clamp(double(charge)*INV_B*inv,-384.,768.)+32*bad;
     int net=W[u][y]+W[x][w]-W[x][y]-W[z][w]-int(cost);
     int tmp[505];
     for(int a=j;a<=min(k,N-1);a++){int d=s.p[a];tmp[a]=W[z][d];W[z][d]=-1073741824;}
     // Shift into an unsigned range before packing the two endpoints.
     int constant=4096+net,tag=y*512+z;
     for(int v=0;v<N;v++){
      int merit=clamp(constant+W[z][v],0,8191);
      dest[v]=max(dest[v],merit*L+tag);
     }
     for(int a=j;a<=min(k,N-1);a++){int d=s.p[a];W[z][d]=tmp[a];}
     VERIFY
    }
   }
   POLICY
  }
  STOP
 }
 double credit(int u,int v)const{
  if(!mode||u>=N||v>=N||u<0||v<0||!relief.strength)return 0.;
  return clamp(((tab[u][v]>>18)-4096-W[u][v])*(scal/256.),0.,relief.limit);
 }
 int propose(const State&s,int g,Chronicle::Trio*options,int tc){
  if(!(mode&1)||!relief.strength)return tc;
  int u=s.p[g-1],v=s.p[g];int val=tab[u][v];int y=(val>>9)&511,z=val&511;
  if((val>>18)<3072)return tc;
  int j=s.pos[y],k=s.pos[z]+1;
  if(k<=j||k-j>16||!(k<g||j>g)||tc>=59)return tc;
  REPLAY
  options[tc++]={g,j,k};return tc;
 }
} inlay;
