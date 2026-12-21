// Let a promising first rotation borrow from its weakest new link.
// Recover the full loss, including every position charge, before committing.
static void finish(State&s,double stop,int r){
 WindowPenalty w;
 fill_n(w.multiplier,N,4);
 w.init(s);
 prevDepth=6;extension=.22*scal;
 for(int len=1;len<=r&&elapsed()<stop;len++){
  for(int gap=1;gap+len<=N;gap++){
   if(elapsed()>=stop)return;
   for(int a=0;a+len+gap<=N;a++)for(int dir=0;dir<(len==gap?1:2);dir++){
    Move m;
    m.a=a;m.c=a+len+gap-1;m.b=a+(dir?gap:len);
    deltaBlock(s,m);
    double d=deltaF(s,m,1);
    if(d<-.93*scal||!feasibleBlock(s,m))continue;
    if(d>1.e-11)turn(s,w,m,0);
    else if(!chainStep(s,w,m,d-1.e-10,1,10,prevDepth))continue;
    if(!w.total&&validOrder(s.p)&&fullCost(s.p)<=B&&scoreF(s.p)>BEST_F)offerBest(s);
    else return;
   }
  }
 }
}
