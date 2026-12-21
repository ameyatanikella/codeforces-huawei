// The value of leaving a join for the next rotation depends on which
// alternatives can actually be realized. Learn the residual over its
// current estimated cost from earlier search states on the same input.
struct GapValue{
 int mode;
 double gain,back,cut;
 struct Mark{float val;int age;};
 Mark exact[505][505];
 double left[505],right[505];
 double get(int x,int y){
  if(mirrored)swap(x,y);
  auto &t=exact[x][y];
  double move=(mode&1)?left[x]+right[y]:0.;
  if(!(mode&32)&&t.age&&tide.at-t.age<4*N)move+=t.val;
  return move*gain*scal;
 }
 void update(int x,int y,double target){
  if(mirrored)swap(x,y);
  auto &t=exact[x][y];
  double known=mode&1?left[x]+right[y]:0.;
  double change=clamp(target,-.7,.45)-known;
  if((mode&1)!=0){
   left[x]+=.085*change;right[y]+=.085*change;
  }
  if(!(mode&32)){
   if(tide.at-t.age>=4*N)t.val=0;
   t.val+=.44*(change-t.val);
   t.age=tide.at;
  }
 }
 void learn(int x,int y,double price,double margin,double best,bool did,bool full){
  double delta;
  if(mode&2){
   double advantage=(margin+price)/scal;
   delta=(full?.17:did?.038:-.16)-clamp(advantage*.47,-.10,.17);
  }else{
   double added=(best-margin)/scal;
   if(!did&&!full)added-=.12;
   delta=added-price/scal;
  }
  update(x,y,delta);
 }
} bank;
