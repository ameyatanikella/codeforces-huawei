// A population of orderings. Similar individuals compete for one slot.
// Only aggregate frequencies, not partial routes, enter proposals.
struct Elite {
 static const int K=24;
 int nb=0,out[K][505],freq[505][505]={},to[505][K],cnt[505],alt[505][16];
 double fit[K],pressure;
 int stamps[K],epoch=0;
 int replace=atoi(envs("AD","6"));
 double bonus=atof(envs("BONUS",".18")),div=atof(envs("DIV",".08"));
 void observe(const State&s,double f,double scale){
  int v[505];
  for(int i=0;i<N;i++)v[s.p[i]]=s.at(i+1);
  ++epoch;
  int best=-1,dist=N+1,weak=0;double low=1.e50;
  for(int j=0;j<nb;j++){
   int d=0;
   for(int u=0;u<N;u++)d+=out[j][u]!=v[u];
   if(d<dist)dist=d,best=j;
   double score=fit[j]-scale*.018*(epoch-stamps[j]);
   if(score<low)low=score,weak=j;
  }
  int pos=best;
  if(dist>div*N){
   if(nb<K)pos=nb++;
   else if(f>low)pos=weak;
   else return;
  }else if(f<fit[pos])return;
  stamps[pos]=epoch;fit[pos]=f;
  for(int u=0;u<N;u++){
   int y=out[pos][u];
   if(y>=0)--freq[u][y];
   out[pos][u]=v[u];
   if(v[u]>=0)++freq[u][v[u]];
  }
 }
 void prepare(const State&s){
  for(int i=0;i<N;i++){
   int u=s.p[i],n=0;
   for(int j=0;j<nb;j++){
    int v=out[j][u];
    if(v>=0&&v!=s.at(i+1))to[u][n++]=v;
   }
   cnt[u]=n;
   if(n)for(int j=0;j<16;j++)alt[u][j]=to[u][j*n/16];
  }
 }
 Elite(){memset(out,-1,sizeof out);}
} elite;
