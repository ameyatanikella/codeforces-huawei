// Cheapest possible change in the interactions incident on u at a given slot.
// A forced predecessor is already left of u. Sort the savings of the others.
// The sum for two adjacent slots is convex too. It guides proposals only.
static double tax[505][505],toll;
static ll prof[505][505];
static int lowP[505],highP[505];
static void slotPrices(){
 for(int u=0;u<N;u++){
  int l=0,n=0;ll a[505];
  for(int v=0;v<N;v++)if(u!=v){
   if(isAnc(u,v)||hi[v]<=lo[u])++l;
   else if(!isAnc(v,u)&&lo[v]<hi[u])a[n++]=O[v]*PIN[u]-O[u]*PIN[v];
  }
  sort(a,a+n);
  ll *p=prof[u];p[l]=0;
  for(int k=0;k<n;++k)p[l+k+1]=p[l+k]+a[k];
  int x=lowP[u]=max(l,lo[u]),y=highP[u]=min(l+n,hi[u]);
  ll base=*min_element(p+x,p+y+1);
  for(int k=x;k<=y;k++)p[k]-=base;
 }
 for(int u=0;u<N;u++)for(int v=0;v<N;v++){
  int l=max(lowP[u],lowP[v]-1),r=min(highP[u],highP[v]-1);
  if(l>r){tax[u][v]=1e5;continue;}
  auto f=[&](int k){return prof[u][k]+prof[v][k+1];};
  while(l<r){int m=(l+r)/2;if(f(m+1)<f(m))l=m+1;else r=m;}
  tax[u][v]=INV_B*f(l);
 }
}
