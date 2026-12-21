// Local diagnostics only. No random draws or output affect the solver.
struct LabProgress{
 long samples{},proposals{},accept{},churn{},raised{},valid{},last{};
 double mean_gap=0,change=0,heat=0,walk{},seed{},fg{-1.e10},startTime{};
 double levels[5]{};
 int k=0;
 static double points(){
  return BEST.p.empty()||!U?0.:100.*exp(BEST_F)/U;
 }
 void begin(double t){
  seed=points();fg=BEST_F;startTime=t;
 }
 void take(const State&s,long i,long ac,int changed,int debt,double temp,double frac){
  samples++;proposals=i;accept=ac;churn+=changed;
  double best=points();
  if(isfinite(BEST_F)){
   raised+=BEST_F>fg+1.e-12;
   if(BEST_F>fg+1.e-12)last=samples;
   fg=BEST_F;
   mean_gap+=best-100.*exp(s.F())/U;
  }
  heat+=temp;change+=changed>0;valid+=debt==0;
  while(k<5&&frac>=(k==0?.12:k==1?.32:k==2?.55:k==3?.76:.90))levels[k++]=best;
 }
 void end(){
  walk=points();while(k<5)levels[k++]=walk;
 }
 void show(){
  if(!samples)return;
  fprintf(stderr,"observe %d %ld %ld %ld %ld %ld %ld %ld %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f %.9f\n",N,samples,proposals,accept,churn,raised,valid,last,mean_gap/samples,change/samples,heat/samples,seed,levels[0],levels[1],levels[2],levels[3],levels[4],walk,points(),startTime,elapsed());
 }
} labProgress;
