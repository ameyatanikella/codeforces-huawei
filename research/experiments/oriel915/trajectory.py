from thin import *
def sample(z=None):
 z=z or lean()
 z=one(z,'static void anneal(','''struct Track{
 int stamp=0;double last=0,best=-1.e30;
 int arc[505][505]={},first[505],lastP[505],lastH[505],seen[505][505]={};
 int incumbent[51][505];
 void record(const State&s,long it,long acc,double frac,double invT,double price,double pres,const WindowPenalty&w){
  int u=int(50*frac);
  if(stamp>u||BEST.p.empty())return;
  int n=0,h=0,k=0,fresh=0,keep=0,dist=0,activity=0;double gap=0.;
  for(int i=0;i<N;i++){
   int a=s.p[i],b=i+1<N?s.p[i+1]:N;
   int l=BEST.p[i],r=i+1<N?BEST.p[i+1]:N;
   if(mirrored){a=s.p[N-1-i];b=i+1<N?s.p[N-2-i]:N;l=BEST.p[N-1-i];r=i+1<N?BEST.p[N-2-i]:N;}
   incumbent[stamp][l]=r;
   k+=lastP[a]!=b;
   h+=lastH[l]!=r;
   n+=s.at(s.pos[l]+(mirrored?-1:1))!=(r==N?-1:r);
   fresh+=seen[a][b]==0;seen[a][b]++;
   keep+=arc[l][r]==0;arc[l][r]++;
   dist+=abs(s.pos[l]-BEST.pos[l]);
   lastP[a]=b;lastH[l]=r;
  }
  fprintf(stderr,"s %d %.6f %ld %ld %.8f %.10f %.10f %.6f %.6f %.6f %d %d %d %d %d %d %d\\n",stamp,elapsed(),it,acc,frac,s.F(),BEST_F,1./(invT*scal),price,pres/scal,w.total,n,h,k,fresh,keep,dist);
  ++stamp;
 }
 void end(){
  if(BEST.p.empty())return;
  for(int i=0;i<stamp;i++){
   int same=0;
   for(int k=1;k<N;k++){
    int a=BEST.p[k-1],b=BEST.p[k];
    if(mirrored)swap(a,b);
    same+=incumbent[i][a]==b;
   }
   fprintf(stderr,"q %d %d\\n",i,same);
  }
  fprintf(stderr,"b %d %.10f %.8f\\n",N,BEST_F,U);
 }
} track;
static void anneal(''')
 z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   track.record(s,iters,accepted,frac,invT,price,pressure,win);''')
 z=one(z,' string buf;', ' track.end();string buf;')
 return z
if __name__=='__main__':build('trajectory',sample())
