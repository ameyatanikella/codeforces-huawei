// One short annealing pass with the links inside a group fixed.
// Prices, feasibility, and the final order still use the original jobs.
static int coarseWalk(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 auto&l=lump;
 int mode=l.mode;
 l.group(s,r);
 int saved=tide.at,changes=0;
 int steps=mode&128?2048:mode&256?128:512;
 double rate=invT/(mode&512?1.34:mode&1024?.65:1.);
 extension=recovery/rate;
 for(int trial=0;trial<steps;trial++){
  ++l.attempts;
  Move m;
  if(!l.propose(s,m,r))continue;
  double d=deltaF(s,m,1,price)+relief.add(s,m);
  double coin=coins[r.next()&4095]/rate;
  int old=w.before(m);
  double pay=d+coin,margin=pay+old*pressure;
  if(margin<-(mode&2048?.7:.265)*scal)continue;
  if(!precedenceBlock(s,m))continue;
  auto reject=[&](int z){return pay<=z*pressure;};
  int diff=margin<=0?w.forbidden:w.delta(s,m,old,reject);
  if(diff!=w.forbidden&&!reject(diff)){
   if(tide.avoid(s,m,pay-pressure*diff))continue;
   turn(s,w,m,diff);
  }else{
   prevDepth=layers;++l.steps;
   if(!chainStep<true>(s,w,m,pay,price,pressure,prevDepth)){
    if(mode&65536)l.verify(s,w);
    continue;
   }
  }
  ++changes;
  tide.record(s);double prior=BEST_F;
  if(!w.total)offerBest(s);
  l.earned+=BEST_F>prior+1.e-12;
  if(mode&65536)l.verify(s,w);
 }
 l.taken+=changes;
 if(mode&65536)l.verify(s,w);
 return changes;
}
