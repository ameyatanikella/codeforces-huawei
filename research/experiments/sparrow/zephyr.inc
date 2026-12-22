// A shared perturbation for a run of proposals. The charge for an edge
// is the same wherever a move encounters it, including in a failed
// continuation. Its inverse has opposite charge. Refresh it separately
// from the ordinary annealing draw and leave the incumbent untouched.
struct Zephyr{
 int mode=0;
 float raw[505][505];
 float pulse[32768];
 double next=0;
 RNG r{400581};
 TRACE
 void prepare(){
  for(int i=0;i<32768;i++)pulse[i]=float((r.uni()+r.uni()-1.)*2.449489743);
 }
 void freeze(){
  if(!(mode&1))return;
  memcpy(raw,relief.rebate,sizeof raw);
  next=0;
 }
 void refresh(const State&s,double f,int iter,double invT){
  if(!(mode&1)||!relief.strength)return;
  if(iter<next)return;
  int span=mode&2?8192:mode&4?131072:32768;
  next=iter+span;
  double heat=mode&8?.21:mode&16?.72:mode&32?1.05:.43;
  double from=mode&64?.61:.155,end=mode&128?.725:.955;
  double strength=heat*clamp(min(f-from,end-f)*22.,0.,1.);
  float scale=float(min(.096*scal,strength/invT));
  MEASURE
  for(int a=0;a<N;a++){
   int i=r.range(32768-505);
   for(int b=0;b<N;b++){
    float x=pulse[i+b]*scale;
    if(mode&256)x=max(0.f,x)*1.6f;
    if(mode&512)x=min(0.f,x)*1.6f;
    relief.rebate[a][b]=raw[a][b]+x;
   }
  }
  if(mode&1024)for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   relief.rebate[a][b]=raw[a][b];
  }
  if(mode&2048)for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   relief.rebate[a][b]=raw[a][b]+abs(relief.rebate[a][b]-raw[a][b]);
  }
  CHECK
 }
} zephyr;
