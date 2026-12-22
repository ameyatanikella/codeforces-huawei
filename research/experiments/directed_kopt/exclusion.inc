// The price of forcing or losing an arc in a directed assignment.
// Each vertex of the residual graph represents a matched row. Moving
// from a to b means that a takes b's column, leaving b to reroute.
// Close this exchange by its shortest alternating path back to a.
HX
struct Exclusion{
 static constexpr int big=268435456;
 static constexpr int scale=8192;
 int dist[505][512],row[505],col[505],second[505];
 int change[505][505];
 void measure(const vector<double>&score,int n){
  auto owner=assignment(score,n,-1);
  for(int k=0;k<n;k++){
   int u=owner[k+1]-1;
   row[u]=k;col[k]=u;
  }
  for(int a=0;a<n;a++){
   int self=int(score[a*n+row[a]]);
   for(int b=0;b<n;b++)dist[a][b]=self-int(score[a*n+row[b]]);
  }
  for(int k=0;k<n;k++){
   for(int i=0;i<n;i++){
    int a=dist[i][k];
    if(i==k||a>=big/2)continue;
    int* d=dist[i];
    for(int j=0;j<n;j++)d[j]=min(d[j],a+dist[k][j]);
   }
  }
  for(int a=0;a<n;a++){
   int best=big,base=int(score[a*n+row[a]]);
   for(int j=0;j<n;j++){
    if(j==row[a])continue;
    int v=base-int(score[a*n+j])+dist[col[j]][a];
    change[a][j]=v;best=min(best,v);
   }
   second[a]=best;
   change[a][row[a]]=-best;
  }
 }
 void run(const Calendar&cal,const float mass[][505],bool fitted){
  int n=N+1;
  vector<double> score(n*n,-big);
  for(int i=0;i<N;i++){
   if(lo[i]==0)score[N*n+i]=0;
   if(hi[i]+1==N)score[i*n+N]=0;
   for(int j=0;j<N;j++){
    double p=mass[i][j];
    if(!p)continue;
    double x=(sv(i,j)*cal.r-.002*rv(i,j)-.21*tax[i][j])/cal.unit;
    double z=fitted?.075*log(max(1.e-12,p)):x-.026*min(6.,cal.gap(i,j));
    score[i*n+j]=round(clamp(z,-9.,9.)*scale);
   }
  }
  measure(score,n);
 }
} exclusion;
LX
