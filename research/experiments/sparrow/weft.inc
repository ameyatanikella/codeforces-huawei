// Prefix DP at the current search prices. Earlier trajectories obey the
// DAG, but their placement may still require a temporary penalty. Keep
// all official score checks outside the relaxed objective.
struct Weft{
 int mode=0,cycles=0,updates=0,records=0,feasible=0,checks=0;
 double next=0,step=0,spent=0,added=0,paid=0;
 int count=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  next=mode&1?.32:mode&2?.642:.45;
  step=mode&4?.016:mode&8?.083:.043;
  count=mode&16?180:mode&32?960:mode&64?1450:470;
 }
 void run(State&s,WindowPenalty&w,double f,double price,double pressure,double stop){
  ++cycles;double t=elapsed();next=f+step;
  auto total=[&](const State&z){
   int sum=0;
   for(int k=0;k<N;k++)sum+=w.multiplier[z.p[k]]*WindowPenalty::distance(z.p[k],k);
   return sum;
  };
  auto energy=[&](const State&z,int debt){return z.F()-(price-1.)*z.cost*INV_B-debt*pressure;};
  State trial=(mode&128)?BEST:s;
  int back=count;
  if(mode&512)back=int(count*(.5+f));
  if(mode&1024)back=min(2000,net.n);
  int cap=mode&2048?0:mode&4096?2:8;
  double multiplier=mode&8192?2.:mode&16384?.63:mode&32768?4.:1.;
  net.solve(trial,stop,max(0,net.n-back),(mode&65536)?1.:price,&w,multiplier*pressure,cap);
  int debt=total(trial);
  if(!debt){
   ++feasible;
   if(trial.F()>BEST_F+1e-12){
    ++records;added+=trial.F()-BEST_F;
    if(mode&131072)if(!validOrder(trial.p)||trial.cost!=fullCost(trial.p)||trial.cost>B)abort();
    offerBest(trial);
   }
  }
  double gain=energy(trial,debt)-energy(s,w.total);
  if(gain>1.e-11&&(!(mode&262144)||!debt)){
   if(mode&131072){
    if(!validOrder(trial.p,8)||trial.cost!=fullCost(trial.p)||trial.cost>B||abs(trial.F()-scoreF(trial.p))>1.e-9)abort();
    ++checks;
   }
   updates++;paid+=gain;s=std::move(trial);w.total=debt;w.init(s);tide.record(s);
   if(w.total)for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  }
  spent+=elapsed()-t;
 }
 void show(){fprintf(stderr,"weft %d %d %d %d %d %.5f %.6f %.6f\n",cycles,updates,records,feasible,checks,spent,added,paid);}
} weft;
