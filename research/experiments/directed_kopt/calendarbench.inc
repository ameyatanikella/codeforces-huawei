static int collectData(){
 int m=readInt(),n=0;
 static int used[505][505];
 for(int z=0;z<m;z++){
  vector<int>p(N);
  for(int&x:p)x=readInt()-1;
  if(!validOrder(p)||fullCost(p)>B)abort();
  for(int i=1;i<N;i++)used[p[i-1]][p[i]]++;
 }
 if(m<8)abort();
 double maxRowS=0;
 for(int i=0;i<N;i++){
  double value=0;
  for(int j=0;j<N;j++)value=max(value,sv(i,j));
  maxRowS+=value;
 }
 QG_EST=max(1.,Qsum+.7*maxRowS);
 toll=.15;slotPrices();edgePrices(1./QG_EST);
 static Calendar cal;
 double t=elapsed();
 cal.prepare();
 FILE *data=fopen(getenv("FEATURE_PATH"),"wb");if(!data)abort();
 RNG sample(172863+N*427);
 int positives=0;
 for(int u=0;u<N;u++){
  for(int v=0;v<N;v++){
   if(weight[u][v]<-100.){
    if(used[u][v])abort();
    continue;
   }
   float target=float(used[u][v])/m;
   double p=cal.edge[u][v]*cal.d[u]*cal.a[v];
   int div=(target>0||p>.0015||!getenv("SLIM"))?1:p>.000015?7:77;
   if(div>1&&sample.range(div))continue;
   auto x=cal.describe(u,v);
   for(float r:x)if(!isfinite(r))abort();
   float meta[4]={target,float(div),float(u),float(v)};
   if(fwrite(meta,sizeof(meta),1,data)!=1||fwrite(&x,sizeof(x),1,data)!=1)abort();
   n++;positives+=used[u][v];
  }
 }
 if(fclose(data)||positives!=m*(N-1))abort();
 printf("%d %d %.6f\n",n,positives,elapsed()-t);
 return 0;
}
