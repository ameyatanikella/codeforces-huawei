// Estimate the number of jobs crossing an average cut between two competitive orders.
// Inputs to the estimator are the raw instance and contrasts from this one trajectory.
struct RangeModel{
 double intensity=atof(envs("ADAPT","1")),pulse=atof(envs("PRICEC","1")),cool=atof(envs("TARGETC","1")),refresh=atof(envs("REFRESHC","1"));
 int learn=atoi(envs("LAGC","1")),mode=atoi(envs("CLASSC","0"));
 double staticLevel=0,adjustedLevel=0,strength=0,latest=.42,total=0;
 int epoch=0,recorded=0;
 int16_t saved[8][505];
 double scaled(double y)const{
  if(mode==1)y=1.24+1.11*log(N/360.);
  if(mode==2)return intensity;
  return clamp((N-100)/100.,0.,1.)*intensity*clamp((y-1.27)/.60,-1.,1.);
 }
 void start(int arcs){
  double openness=0,tight=0,a=0;
  ll o=0,p=0;
  for(int j=0;j<N;++j){o+=O[j];p+=PIN[j];}
  for(int j=0;j<N;++j){
   double w=(hi[j]-lo[j]+1.)/N;
   openness+=w;tight+=log(w);
   a+=abs(double(o)*PIN[j]-double(p)*O[j]);
  }
  double m=1.8+1.86*log(N/360.)-.51*log1p(double(arcs)/N)+(.72*openness+.36*tight)/N-.043*log(.1+a*INV_B);
  staticLevel=adjustedLevel=m;strength=scaled(m);
 }
 void sample(const State&s,double fraction){
  if(!learn||recorded>=7)return;
  auto&old=saved[epoch&7];
  if(epoch>=8&&fraction>=latest){
   double d=0;
   for(int j=0;j<N;++j)d+=abs(s.pos[j]-old[j]);
   total+=d/(2*N);
   latest+=.01;
   if(++recorded==7){
    adjustedLevel=-.18+.47*staticLevel+.65*log1p(total/recorded);
    strength=scaled(adjustedLevel);
   }
  }
  copy_n(s.pos.data(),N,old);epoch++;
 }
} rangeModel;
