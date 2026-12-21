// Each third agent must lie on a common side of a consecutive pair.
// before[u][k] = excess cost of putting k before u over its cheapest legal relation.
// The reverse quantity is analogous. Incompatible relations get a large sentinel.
static int frontC[505][504],backC[505][504];
static double charge[505][505],pen0,pen1;
static void bundle(){
 const int inf=900000000;
 for(int i=0;i<N;i++)for(int k=0;k<N;k++){
  int d=int(O[k]*PIN[i]-O[i]*PIN[k]);
  bool a=k!=i&&(isAnc(i,k)||hi[k]<=lo[i]);
  bool b=k!=i&&(isAnc(k,i)||lo[k]>=hi[i]);
  frontC[i][k]=b?inf:a?0:max(0,d);
  backC[i][k]=a?inf:b?0:max(0,-d);
 }
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){
  ll cost=0;
  for(int k=0;k<N;k++)cost+=min(frontC[i][k]+frontC[j][k],backC[i][k]+backC[j][k]);
  charge[i][j]=(cost+frontC[j][i])*INV_B;
  charge[j][i]=(cost+frontC[i][j])*INV_B;
 }
}
