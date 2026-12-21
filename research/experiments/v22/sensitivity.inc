// Reassign along the least costly alternating cycle through a proposed edge.
// For the row i, choosing column j displaces the row matched to j. The latter
// can reclaim the column matched to i through any sequence of other rows.
static double strength,feedback,stretch,wt;
static double alt[505][505];
static void sensitivity(){
 int n=N+1;
 for(int i=0;i<N;i++){
  for(int j=0;j<N;j++)arr[i][j]=weight[i][j]<-1e6?1e3:-weight[i][j]+(wt-toll)*tax[i][j];
  arr[N][i]=lowP[i]==0?wt*prof[i][0]*INV_B:1e3;
  arr[i][N]=highP[i]==N-1?wt*prof[i][N-1]*INV_B:1e3;
 }
 arr[N][N]=1e3;
 match(n);
 static double d[505][505];
 for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][owner[j]]=max(0.,arr[i][j]-du[i]-dv[j]);
 if(stretch>0)for(int k=0;k<n;k++)for(int i=0;i<n;i++){
  double cost=d[i][k];
  if(cost>.012)continue;
  for(int j=0;j<n;j++)d[i][j]=min(d[i][j],cost+d[k][j]);
 }
 for(int i=0;i<N;++i)for(int j=0;j<N;++j){
  double cost=arr[i][j]-du[i]-dv[j];
  if(stretch>0)cost+=stretch*min(.012,d[owner[j]][i]);
  alt[i][j]=min(.004,max(0.,cost));
  weight[i][j]-=strength*alt[i][j];
 }
}
