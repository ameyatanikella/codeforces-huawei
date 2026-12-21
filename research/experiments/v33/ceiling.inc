// Conditional on the reference quality, maximize a log-score tangent
// over a superset of directed Hamiltonian paths. Node N is the dummy.
static double aCost[505][505],dualL[506],dualR[506],gap[506];
static int mate[506],way[506]; static bool seen[506];
static double dualUpper(double totalQ,bool priced){
 int n=N+1;
 for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
  int x=i-1,y=j-1;
  double a=1e6;
  if(x==N){if(y<N&&lo[y]==0&&pred[y].empty())a=0.;}
  else if(y==N){if(hi[x]==N-1&&succ[x].empty())a=0.;}
  else if(canBeAdj(x,y))
   a=.002*rv(x,y)-sv(x,y)/totalQ+(priced?.25*fuse[x][y]:0.);
  aCost[i][j]=a;
 }
 fill_n(dualL,n+1,0.);fill_n(dualR,n+1,0.);fill_n(mate,n+1,0);
 for(int i=1;i<=n;i++){
  mate[0]=i;int j=0;fill_n(gap,n+1,1.e20);fill_n(seen,n+1,false);
  do{
   seen[j]=true;int r=mate[j],next=0;double v=1.e20;
   for(int h=1;h<=n;h++)if(!seen[h]){
    double e=aCost[r][h]-dualL[r]-dualR[h];
    if(e<gap[h])gap[h]=e,way[h]=j;
    if(gap[h]<v)next=h,v=gap[h];
   }
   for(int h=0;h<=n;h++)if(seen[h])dualL[mate[h]]+=v,dualR[h]-=v;else gap[h]-=v;
   j=next;
  }while(mate[j]);
  while(j){int q=way[j];mate[j]=mate[q];j=q;}
 }
 // Build conservative row potentials from the column potentials.
 double lower=0,primal=0;
 for(int i=1;i<=n;i++){
  double l=1e20;
  for(int j=1;j<=n;j++)l=min(l,aCost[i][j]-dualR[j]);
  lower+=l+dualR[i];primal+=aCost[mate[i]][i];
 }
 if(fabs(primal-lower)>1.e-8)exit(4);
 return 100*totalQ/U*exp(Qsum/totalQ-1-baseBill*INV_B-lower+1e-10);
}
