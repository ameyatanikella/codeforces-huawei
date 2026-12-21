 // Relax the suffix to a longest walk with duration and start windows.
 // Row and column prices remove the value of repeatedly using a good job.
 static constexpr double none=-1e40;
 double guide=atof(envs("GUIDE",".68")),clip=atof(envs("CUTMAX","1.2"));
 int keep=atoi(envs("TOP","5")),loops=atoi(envs("PRICEPASS","2"));
 double tailV[501][M],row[M],col[M],debited[M],normal[M],limit[M];
 double priceEdge[M][M];int jump[M][K],countJ[M];
 bool companion(int a,int b,int t){
  if(a==b)return false;
  if(a==units)return job[b].early<=0&&job[b].late>=0;
  auto &u=job[a];
  if(b==units)return u.early+u.len<=t&&u.late+u.len>=t;
  auto &v=job[b];
  return !u.pred.has(b)&&max(v.early,u.early+u.len)<=min(v.late,u.late+u.len);
 }
 void relax(){
  int m=units,T=pi[m];
  for(int i=0;i<=m;i++){
   row[i]=col[i]=0;
   for(int j=0;j<=m;j++)priceEdge[i][j]=companion(i,j,T)?value[i][j]:none;
  }
  for(int x=0;x<loops;x++){
   for(int i=0;i<=m;i++){
    double v=none;
    for(int j=0;j<=m;j++)v=max(v,priceEdge[i][j]-col[j]);
    row[i]+=.60*(v-row[i]);
   }
   for(int j=0;j<=m;j++){
    double v=none;
    for(int i=0;i<=m;i++)v=max(v,priceEdge[i][j]-row[i]);
    col[j]+=.60*(v-col[j]);
   }
  }
  for(int i=0;i<=m;i++){
   int n=0;int *list=jump[i];double *a=priceEdge[i];
   limit[i]=none;
   debited[i]=row[i]+col[i];
   for(int j=0;j<=m;j++){
    if(a[j]<none/2)continue;
    a[j]-=row[i]+col[j];
    if(j==m)continue;
    if(!keep||(n==keep&&a[j]<=a[list[n-1]])){
     limit[i]=max(limit[i],a[j]);continue;
    }
    if(n==keep)limit[i]=max(limit[i],a[list[--n]]);
    int p=n++;
    while(p&&a[j]>a[list[p-1]])list[p]=list[p-1],--p;
    list[p]=j;
   }
   countJ[i]=n;tailV[T][i]=a[m];
  }
  double y[M];
  for(int t=T-1;t>=0;t--){
   double high=none;
   for(int j=0;j<m;j++){
    auto &v=job[j];
    y[j]=v.early<=t&&t<=v.late&&t+v.len<=T?tailV[t+v.len][j]:none;
    high=max(high,y[j]);
   }
   for(int i=0;i<=m;i++){
    auto &u=job[i];double z=none;
    if(i==m?!t:(u.early+u.len<=t&&t<=u.late+u.len)){
     // Every omitted entry is bounded by limit[i] + max y.
     z=limit[i]+high;
     for(int p=0;p<countJ[i];p++){
      int j=jump[i][p];
      z=max(z,priceEdge[i][j]+y[j]);
     }
    }
    tailV[t][i]=z;
   }
  }
  double a=0;
  for(int i=0;i<m;i++){
   a+=debited[i];normal[i]=tailV[pi[i+1]][i]+row[i]-a;
  }
 }
