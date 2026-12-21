// Search through temporary losses, paying back the whole deficit before
// keeping any exchange. The actual solution is the only starting state.
static void ice(State&s,RNG&r,double stop){
 if(N<50||BEST.p.empty()||elapsed()>=stop)return;
 s=BEST;
 WindowPenalty w;
 fill_n(w.multiplier,N,4);w.init(s);
 double unit=.001+38*min(.01,s.invQG);
 extension=unit;
 prevDepth=layers;
 for(int reps=0;elapsed()<stop;reps++){
  for(int it=0;it<64;it++){
   Move m;
   if(!quick(s,r,m))continue;
   double x=deltaF(s,m,1);
   if(x<=-unit||!precedenceBlock(s,m))continue;
   if(x>0&&feasibleBlock(s,m)){
    applyMove(s,m);
   }else if(!chainStep(s,w,m,x,1.,1.,prevDepth))continue;
   if(validOrder(s.p))offerBest(s);
   s=BEST;w.total=0;w.init(s);
  }
  tick++;
 }
}
