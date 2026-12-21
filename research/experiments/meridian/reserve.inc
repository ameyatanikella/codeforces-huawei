// Learn the recoverable part of a poor connection from the outcomes of
// previous chains in this instance. A price is carried separately for
// each end, so new pairs can use evidence from nearby repairs.
struct Reserve{
 int cfg=0;
 struct Port{
  float val=0,seen=0;
  void learn(double e,double rate){
   seen=min(40.f,seen+1);
   val+=rate*e;
   val=clamp(val,-.32f,.32f);
  }
 };
 Port L[505],R[505];
 int opens=0,solves=0;
 double importance=0,trend=0,alpha=0,credit=0,tilt=0,correction=0;
 double gain=0,decay=0;
 void init(int x){
  cfg=x;
  alpha=x&1?.0:x&2?1.25:.66;
  credit=x&4?.0:x&8?1.:.48;
  gain=x&16?.042:x&32?.31:.14;
  decay=x&64?.95:.69;
 }
 double signal(int x,int y){
  if(mirrored)swap(x,y);
  return L[x].val+R[y].val;
 }
 void sample(int x,int y,double original,double net,double room,bool solution,bool progress){
  int a=x,b=y;
  if(mirrored)swap(a,b);
  Port &u=L[a],&v=R[b];
  double known=u.val+v.val;
  double gap=(room+net)/scal;
  // Censor failures that were far from break-even, and easy closures.
  double e=solution?.155:progress?.022:-.123;
  double diff=e-clamp(.46*gap,-.096,.142);
  if(cfg&128)diff=e-clamp(.38*(room+.72*original)/scal,-.118,.139);
  diff-=known;
  u.learn(diff,gain*.52);v.learn(diff,gain*.52);
  ++opens;solves+=solution;
 }
 void refresh(double f,double T){
  for(int x=0;x<N;x++){L[x].val*=decay;R[x].val*=decay;}
  double close=double(solves+1)/(opens+2);
  if(opens>100)trend+=.29*(close-trend);
  opens=solves=0;
  importance=clamp((.97-f)*6.,0.,1.);
  tilt=(cfg&256?.076:cfg&512?-.048:0.)+(cfg&1024?.37*(.2-trend):0.);
  correction=cfg&2048?.0:importance*credit;
 }
} reserve0;
