// A local time-randomized perturbation experiment. Sampling depends
// only on the clock, input and replicate. It cannot select an answer.
struct Switchback{
 static constexpr int n=128;
 struct Trace{
  long it,ac;
  double walk,best,cost,risk,debt,frac;
 } v[n+1];
 unsigned mask[n+1];
 int at=-1;
 void start(unsigned long long seed){
  auto next=[&](){
   seed+=0x9e3779b97f4a7c15ULL;
   auto z=seed;
   z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
   z=(z^(z>>27))*0x94d049bb133111ebULL;
   return z^(z>>31);
  };
  for(auto &x:mask)x=unsigned(next()>>48);
 }
 int sign(int i)const{return (mask[at]>>i&1)?1:-1;}
 void read(const State&s,const WindowPenalty&w,long it,long ac,double f){
  int j=min(n,int(f*n));
  if(j<=at)return;
  while(at<j){
   v[++at]={it,ac,100.*exp(s.F())/U,100.*exp(BEST_F)/U,s.cost*INV_B,.002*s.E,double(w.total),f};
  }
 }
 void show(){
  for(int k=0;k<=at;k++){
   auto &r=v[k];
   fprintf(stderr,"sw %d %u %ld %ld %.10f %.10f %.10f %.10f %.0f %.7f\n",k,mask[k],r.it,r.ac,r.walk,r.best,r.cost,r.risk,r.debt,r.frac);
  }
 }
} swatch;
