// Keep the main walk alive while several small, cold descents sample
// which edges survive local improvement. Statistics refer to canonical
// edge directions across a reversal. A cold path can leave the walk
// only through a separate feasibility check or a fully copied state.
struct Quench{
 int plan=0,seen=0,took=0,promoted=0,hot=0;
 bool active=false;
 double begin=0,until=0,next=.18,rate=0,press=0,mark=0,savedPrice=0,oldStrength=0;
 long count=0,trials=0,checked=0;
 State parent;
 WindowPenalty tab;
 unsigned char freq[505][505]={};
 double length()const{return plan&1?.008:plan&2?.035:.016;}
 void check(const State&s,const WindowPenalty&w){
  if(!(plan&65536))return;
  ll g,e;fullGEi(s.p,g,e);++checked;
  if(s.cost>B||fullCost(s.p)!=s.cost||g!=s.Gi||e!=s.Ei)abort();
  int d=0;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   if(s.pos[v]!=i||w.distance(v,i)>8)abort();
   for(int p:pred[v])if(s.pos[p]>=i)abort();
   d+=w.multiplier[v]*w.distance(v,i);
   if(w.total&&w.prefix[i+1]!=d)abort();
  }
  if(w.total!=d)abort();
 }
 void build(double frac,double unit){
  if(!(plan&16)||!seen||!relief.strength)return;
  double scale=unit*(plan&32?.19:plan&64?.034:.087)*clamp((.923-frac)*7.,0.,1.)/(seen+1);
  for(int x=0;x<N;x++)for(int y=0;y<N;y++){
   int n=mirrored?freq[y][x]:freq[x][y];
   relief.rebate[x][y]+=float(scale*n);
  }
 }
 bool probe(State&s,WindowPenalty&w,long it,long&accepted,double f,double&invT,double&price,double&pressure,double unit){
  if(!plan)return false;
  if(!active&&f>=next&&f<.815&&it&&!(it&8191)){
   check(s,w);
   active=true;parent=s;tab=w;
   mark=BEST_F;count=accepted;rate=invT;press=pressure;savedPrice=price;
   oldStrength=relief.strength;
   if(!(plan&512))relief.strength=0.;
   begin=f;until=f+length();next=f+(plan&128?.16:.088);
  }
  if(!active)return false;
  if(f<until){
   double a=(f-begin)/length();
   invT=rate*(1.3+((plan&1024)?1.25:3.4)*a);
   price=1.;
   pressure=max(press,unit*(.006+.064*a*a));
   trials+=256;
   return true;
  }
  check(s,w);
  active=false;++seen;
  if(!w.total)++hot,offerBest(s);
  if(BEST_F>mark+1.e-12)++promoted;
  for(int i=1;i<N;i++){
   int u=s.p[i-1],v=s.p[i];if(mirrored)swap(u,v);
   ++freq[u][v];
  }
  if(plan&8)recent.save(s),chronicle.index();
  relief.strength=oldStrength;invT=rate;pressure=press;price=savedPrice;
  accepted=count;
  if((plan&4)&&s.F()-w.total*pressure>parent.F()-tab.total*pressure)++took;
  else s=parent,w=tab;
  tide.record(s);check(s,w);
  return false;
 }
} quench;
