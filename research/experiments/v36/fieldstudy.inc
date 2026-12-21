#include <cassert>
#include <fstream>
#include <sstream>
static int evaluateStops(char**args){
 for(int j=0;j<N;j++)for(int k=0;k<N;k++)junction[j][k]=(sr(j,k)&131071)+((sr(j,k)>>17)<<19);
 RNG fill(58193);
 for(double &d:shock){double u=(fill.range(1048576)+.5)/1048576.;d=-log(-log(u));}
 ifstream f(args[0]),b(args[1],ios::binary);string line;
 int16_t raw[505];vector<double> fracs;vector<vector<int>> snap;
 while(getline(f,line))if(!line.compare(0,6,"EPOCH ")){
  int iter;double time;string label;istringstream r(line);r>>label>>iter>>time;
  b.read((char*)raw,2*N);assert(b&&r&&iter==16384*(int(fracs.size())+1));
  fracs.push_back(time);snap.emplace_back(raw,raw+N);
 }
 assert(fracs.size()>20&&fracs.back()>.9);
 static Band w;
 auto initScore=[](const State &s){return 100*exp(s.F())/U;};
 double epochs[]={.55,.70,.80,1.};
 for(int j=0;j<4;j++){
  double t=epochs[j];int at=upper_bound(fracs.begin(),fracs.end(),t)-fracs.begin();
  int first=lower_bound(fracs.begin(),fracs.end(),j==3?.28:t-.38)-fracs.begin();
  assert(first>=0&&first<at&&at<=(int)snap.size()&&fracs[at-1]<=t);
  memory0=Survival{};net.n=0;
  BEST=State{};BEST_F=-1.e60;
  auto check=[&](const vector<int>&p){
   if(!validOrder(p)||fullCost(p)>B)return;
   State a;a.init(p);offerBest(a);
  };
  for(int i=0;i<at;i++){
   if(fracs[i]>=.08+memory0.seen*.15){State a;a.init(snap[i]);memory0.update(a);}
   check(snap[i]);
  }
  bool missing=BEST.p.empty();
  auto repair=repairToward(snap[at-1]);check(repair);
  if(BEST.p.empty())check(scheduleBy([](int,int v){return smithRatio(v);}));
  if(BEST.p.empty()){
   printf("%.2f,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0\n",t);continue;
  }
  const int count=min(at-first,j==3?3840:192);
  for(int h=0;h<count;h++){
   int k=at-1-int(ll(h)*(at-first)/count);assert(k>=first&&k<at);
   copy_n(snap[k].data(),N,net.p[net.n++]);
  }
  State s=BEST;
  RNG rng(318901+j*1103);
  fill_n(res,N,0.);fill_n(bid,N,0.);
  edgePrices(1./QG_EST);edgePrices(s.invQG);makeCandidates();
  double entry=initScore(s);
  double beg=elapsed();
  net.solve(s,1.e20);
  double value=initScore(s);
  auto a=s;double first4=0,all12=0,at16=0,at48=0;
  int hits=0,late=0;
  for(int q=1;q<=(j==3?128:12);q++){
   auto [l,h]=w.select(s,rng);
   double old=s.F();w.scan(s,rng,l,h,rng.range(2),1.e20);
   assert(validOrder(s.p)&&s.cost==fullCost(s.p)&&s.cost<=B&&s.F()+1.e-12>=old);
   if(s.F()>old+1.e-12)++hits,late+=q>4;
   if(q==4)first4=initScore(s);
   if(q==12)all12=initScore(s);
   if(q==16)at16=initScore(s);
   if(q==48)at48=initScore(s);
  }
  double end=initScore(s),ms=1000*(elapsed()-beg);
  if(j<3)at16=at48=end;
  double mult=25*(abs(end-value)<1.e-11?value:(end-value)/(s.F()-a.F()));
  double quality=mult*(logq(s.G)-logq(a.G)),bill=mult*INV_B*(a.cost-s.cost),risk=.002*mult*(a.E-s.E);
  assert(fabs(quality+bill+risk-25*(end-value))<1.e-7);
  printf("%.2f,1,%d,%d,%d,%d,%d,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.11g,%.7g\n",
    t,(int)missing,count,at,hits,late,entry,25*(value-entry),25*(first4-value),25*(all12-first4),
    25*(at16-value),25*(at48-at16),25*(end-at48),25*(end-value),quality,bill,risk,ms);
 }
 return 0;
}
