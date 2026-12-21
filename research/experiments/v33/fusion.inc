// x[i][w] is the excess bill for i before w over a pairwise lower bound.
// A selected join i -> j leaves no room for w between the two endpoints.
static ll xBefore[505][505],xAfter[505][505],baseBill;
static double fuse[505][505];
static bool forcedEarlier(int i,int j){return hi[i]<=lo[j]||isAnc(j,i);}
static void jointPrice(){
 const ll bad=1LL<<47;
 baseBill=0;
 for(int i=0;i<N;++i){
  baseBill+=L0*PIN[i]+O[i]*POUT[i];
  for(int j=0;j<i;++j){
   ll a=forcedEarlier(j,i)?bad:O[i]*PIN[j];
   ll b=forcedEarlier(i,j)?bad:O[j]*PIN[i];
   ll z=min(a,b);baseBill+=z;
   xBefore[i][j]=xAfter[j][i]=a-z;
   xBefore[j][i]=xAfter[i][j]=b-z;
  }
 }
 for(int i=0;i<N;++i)for(int j=0;j<i;++j){
  ll val=0;
  for(int k=0;k<N;++k)val+=min(xBefore[i][k]+xBefore[j][k],xAfter[i][k]+xAfter[j][k]);
  // For k=i or k=j one of the two options is always zero.
  fuse[i][j]=INV_B*(val+2*xBefore[i][j]);
  fuse[j][i]=INV_B*(val+2*xBefore[j][i]);
 }
}
