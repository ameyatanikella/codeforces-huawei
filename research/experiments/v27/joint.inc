// Both endpoints of an adjacency see the same external prefix. Work in
// pairwise regrets after removing every forced pairwise contribution.
static int earlier[505][512],later[505][512];
static ll jointMin,common[505][505],firstTax[505],lastTax[505];
static void commonPrefix(){
 jointMin=0;
 for(int u=0;u<N;u++){
  jointMin+=L0*PIN[u]+O[u]*POUT[u];
  firstTax[u]=lastTax[u]=0;
  for(int v=0;v<N;v++)if(v!=u){
   bool before=isAnc(u,v)||hi[v]<=lo[u],after=isAnc(v,u)||hi[u]<=lo[v];
   ll a=O[v]*PIN[u],b=O[u]*PIN[v],p=before?a:after?b:min(a,b);
   if(u<v)jointMin+=p;
   earlier[u][v]=after?1000000001:int(a-p);
   later[u][v]=before?1000000001:int(b-p);
   firstTax[u]+=later[u][v];lastTax[u]+=earlier[u][v];
  }
 }
 for(int u=0;u<N;u++)for(int v=u+1;v<N;v++){
  ll extra=0;
  for(int k=0;k<N;k++)extra+=min(earlier[u][k]+earlier[v][k],later[u][k]+later[v][k]);
  common[u][v]=extra+2LL*later[u][v];
  common[v][u]=extra+2LL*later[v][u];
 }
}
