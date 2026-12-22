// Compare the edge to the other partners actually used for its two
// endpoints. Estimate how long the current solution would have to keep
// that link. Apply temporary relief preferentially to transient links.
struct Mantle{
 int mode=0;
 float mass[505][505];
 int age=0;
 DIAG
 void observed(const State&s){
  if(!(mode&64))return;
  ++age;
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];if(mirrored)swap(a,b);
   mass[a][b]+=1;
  }
 }
 void alter(float q[][505],double scale,double f){
  if(!(mode&1)||recent.count<3||f<(mode&128?.53:0.)||f>(mode&256?.71:1.))return;
  // At most 16 distinct partners per endpoint. Adjust each link once,
  // counting repeat observations in all archive tiers.
  double mag=mode&2?.22:mode&4?1.:.62;
  for(int u=0;u<N;u++){
   for(int k=0;k<recent.count;k++){
    int v=recent.next[u][k];if(v<0)continue;
    int n=0;bool skip=false;
    for(int j=0;j<recent.count;j++)if(recent.next[u][j]==v){
     if(j<k){skip=true;break;}n++;
    }
    if(skip)continue;
    double support=double(n)/recent.count;
    if((mode&64)&&age)support=mirrored?mass[v][u]/age:mass[u][v]/age;
    double gain=mode&8?support:mode&16?1.:sqrt(support);
    double val=q[u][v];
    if(mode&32)q[u][v]=min(.70*scale,val*(1.+mag*gain));
    else q[u][v]=val*(1.-mag*gain);
    if(mode&512)q[u][v]+=scale*.024*mag*gain;
    EVAL
   }
  }
 }
} mantle;
