// Synthetic labels for the training program only.
struct EpisodeLabels{
 int used[505][505]={},m=0;
 double at=0;
 void read(){
  m=readInt();if(m<8)abort();
  for(int z=0;z<m;z++){
   vector<int>p(N);for(int&x:p)x=readInt()-1;
   if(!validOrder(p)||fullCost(p)>B)abort();
   for(int i=1;i<N;i++)used[p[i-1]][p[i]]++;
  }
  at=atof(getenv("TARGET_FRAC"));
 }
 void write(const State&s,double f){
  double t=elapsed();
  FILE *data=fopen(getenv("FEATURE_PATH"),"wb");if(!data)abort();
  RNG sample(172863+N*427);
  int n=0,positives=0;
  episodes.index();
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double p=likely.chance[i][j];
   if(p<=0){if(used[i][j])abort();continue;}
   float target=float(used[i][j])/m;
   int div=(target>0||episodes.history[i][j].seen||p>.0015||!getenv("SLIM"))?1:p>.000015?7:77;
   if(div>1&&sample.range(div))continue;
   auto x=episodes.features(s,i,j,p,f);
   for(float r:x)if(!isfinite(r))abort();
   float meta[4]={target,float(div),float(i),float(j)};
   if(fwrite(meta,sizeof(meta),1,data)!=1||fwrite(&x,sizeof(x),1,data)!=1)abort();
   n++;positives+=used[i][j];
  }
  if(fclose(data)||positives!=m*(N-1))abort();
  printf("episodes %.6f %d %d %.7f %d %d\n",f,n,positives,elapsed()-t,int(mirrored),episodes.observations);
  exit(0);
 }
} episodeLabels;
