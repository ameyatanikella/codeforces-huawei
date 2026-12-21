// An improvement deposits credit. A decline has to spend existing credit.
// Score the entire transaction, including every change of window penalties.
static void creditSearch(State&s,RNG&rng,double deadline){
 if(N<50||s.cost>B)return;
 edgePrices(1./max(1.,Qsum+s.G));
 double unit=.001+38.*min(.01,s.invQG);
 int cells=clamp(atoi(envs("CELLS","64")),1,1024);
 double balance[1024],leak=atof(envs("LEAK",".002"));
 for(int i=0;i<cells;i++)balance[i]=unit*.18;
 const double cap=unit*atof(envs("CAP","1.6"));
 double pressure=unit*.027;
 bool share=getenv("SHARE");
 bool restart=getenv("REBALANCE"),local=getenv("LOCAL");
 double rate=atof(envs("RATIO","1"));
 timeoutR=17;caution=.6;
 int arcs=0;for(auto&a:succ)arcs+=a.size();
 int width=4*arcs<N?6:13;
 scan=2;term=.6;edgeScale=29000/(100/QG_EST+.002);
 for(int i=0;i<N;i++){
  xc[i]=0;
  for(int j=0;j<N;j++)merit[i][j]=int(edgeScale*(sv(i,j)/QG_EST-.002*rv(i,j)));
 }
 edgeScale*=INV_B;
 weightR=.9;limitR=.5;pruneR=.7;scal=unit;therm=1.18;baseNoise=1;lenG=7;keepG=5;
 layers=7;recovery=2.18;nextK=30;stepK=5;invK=5;prepareIncoming();GAP=6;
 maxBlock=4;extendC=6;multiK=4;nShift=6;
 rare=13;activeP=4;oldP=4;coalP=5;conf=1.5;prior=.06;rent=.05;
 fill_n(coalFwd,N,1);fill_n(coalBwd,N,1);
 fill_n(coins,4096,1.0);
 initQ(width);
 WindowPenalty w;fill_n(w.multiplier,N,4);w.init(s);
 const double begin=elapsed();
 int steps=0,success=0;
 double fraction=0,scale=unit*.18,price=1;
 const double extra=atof(envs("PRICE",".71"))*initialExtraPrice(s);
 int legal=0;long trials=0;
 for(; ;++trials){
  if((trials&255)==0){
   double t=elapsed();if(t>=deadline)break;
   fraction=(t-begin)/(deadline-begin+1e-8);
   price=1.+extra*max(0.,1.-fraction/.747);
   tick=1+17+int(trials>>10);
   net.save(s,fraction);
   if(fraction>=.08+memory0.seen*.15)memory0.update(s);
   if(!w.total)legal++;
   if(!(trials&8191)){
    updateCoalitions(s,rng);
    if(trials){
     pressure=clamp(pressure*exp(.12*(.08-legal/32.)),.002*unit,.18*unit);
     if(fraction>.93)pressure=max(pressure,unit*(fraction-.93)*2);
     if(!(trials&65535))w.adjust(s);
    }
    legal=0;
    scale=accumulate(balance,balance+cells,0.)/cells;
    if(!(trials&131071)){
     recent.save(BEST);
     for(int a=0;a<N;a++){
      BESTV[a]=-1e9;
      for(int c:preferred[a])BESTV[a]=max(BESTV[a],sv(a,c)*s.invQG-.002*rv(a,c)-gammaX*bid[c]);
     }
    }
    refreshBad(s);
   }
   int u=(trials>>8)%N;rerank(s,u);pairCuts(s,u);fillQ(u,width);
  }
  int id=rng.range(cells);
  if(restart&&balance[id]<unit*.015){
   int z=rng.range(cells);
   if(z!=id){double v=(balance[id]+balance[z])*.5;balance[id]=balance[z]=v;}
  }
  double credit=balance[id];
  double carry=-1;
  Move m;
  auto r=rng.next();
  if(!(r&15)){
   if(!((r&16)?braid(s,rng,m,4,6):four(s,rng,m,4,6)))continue;
  }else if((r&32)&&credit>1e-12){
   if(!fan(s,rng,m,1./credit,price,pressure*min(10,w.total),carry))continue;
  }else if(!quick(s,rng,m))continue;
  if(local){id=s.p[m.a]%cells;credit=balance[id];}
  double gain=deltaF(s,m,1,price);
  int old=w.before(m);
  bool direct=gain+credit+pressure*old>0;
  if(!direct&&(m.type||gain+credit+rate*max(.32*unit,3.8*scale)<=0))continue;
  int diff=0;
  if(direct){
   auto refuse=[&](int d){return gain+credit<=d*pressure;};
   diff=w.delta(s,m,old,refuse);
   if(diff==w.forbidden||refuse(diff))continue;
  }
  if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m)))continue;
  double netGain=gain-pressure*diff;
  if(direct){
   if(!m.type)turn(s,w,m,diff);else{applyMove(s,m);w.update(s,m,diff);}
  }else{
   double before=s.F()-(price-1)*s.cost*INV_B-pressure*w.total;
   extension=max(.035*unit,scale*2.0);
   prevDepth=layers;
   if(!chainStep(s,w,m,gain+credit,price,pressure,prevDepth))continue;
   netGain=s.F()-(price-1)*s.cost*INV_B-pressure*w.total-before;steps++;
  }
  balance[id]=clamp(credit+netGain-leak*max(0.,netGain),0.,cap);
  if(share){
   int peer=rng.range(cells);
   if(peer!=id){
    double pool=balance[peer]+balance[id];
    double part=max(0.,pool-cap)+rng.uni()*(min(pool,cap)-max(0.,pool-cap));
    balance[id]=part;balance[peer]=pool-part;
   }
  }
  if(!w.total)offerBest(s);
  success++;
 }
 if(w.total)s=BEST;
 fprintf(stderr,"passes %d accepted %d trials %ld mean %.6f\n",steps,success,trials,scale/unit);
}
