// Fast and slow estimates of the edge occupancy under the trajectory.
// Each visit revisits one cell per vertex. Forgetting is lazy.
struct Echo{
 struct Arc{float fast,slow; int last;};
 Arc freq[505][505];
 float fade[3][2048];
 int samples=0,mode;
 double strength=.34;
 bool bright=false;
 void start(int x){
  mode=x;
  for(int i=0;i<2048;i++){
   fade[0][i]=exp(-i/15.);
   fade[1][i]=exp(-i/213.);
   fade[2][i]=exp(-i/52.);
  }
 }
 Arc &cell(int u,int v){return mirrored?freq[v][u]:freq[u][v];}
 void see(const State&s,double frac){
  samples++;
  for(int i=1;i<N;i++){
   int u=s.p[i-1],v=s.p[i];
   Arc&x=cell(u,v);int dt=min(2047,samples-x.last);
   x.fast=x.fast*fade[0][dt]+.064493;
   x.slow=x.slow*fade[1][dt]+.004684;
   x.last=samples;
  }
  strength=mode&4?.78:mode&8?.15:mode&16?-.23:.355;
  if(mode&32)strength*=frac*1.62;
  bright=frac>=.096;
 }
 double belief(int u,int v){
  Arc&x=cell(u,v);if(!x.last)return 0.;
  int dt=min(2047,samples-x.last);
  double x1=x.fast*fade[0][dt],x2=x.slow*fade[1][dt];
  if(mode&128)return fade[2][dt];
  if(mode&256)return min(1.,5.5*x2);
  if(mode&512)return min(1.,3.0*x1);
  return min(1.,(.13*fade[2][dt]+.61*sqrt(x1)+.77*sqrt(x2)));
 }
} echo;
