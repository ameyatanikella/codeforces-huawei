// A penalty can be spread across several arcs in an alternating cycle.
// Use the best replacement cycle's total cost to identify fragile joins.
struct Pivotal{
 int mode=0;
 float chance[505][505];
 double spent=0;
 long visits=0;
 void init(){
  if(!mode||N<50)return;
  double before=elapsed();
  static Calendar cal;
  bool alt=mode&16;
  marginals.prepare(cal,alt);
  static constexpr double coef[2][Calendar::K]={{FIRST_PASS},{SECOND_PASS}};
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double prior=marginals.p[i][j];
   if(!prior)continue;
   double p=prior;
   if(prior>.00003||marginals.cut(i,j)<.16){
    ++visits;
    auto r=marginals.features(cal,i,j);
    double t=0;
    for(int c=0;c<Calendar::K;c++)t+=coef[alt][c]*r[c];
    p=1./(1.+exp(-t));
    if(mode&512)p=1./(1.+exp(-r[1]+4*r[4]));
    if(mode&1024)p=1./(1.+exp(-r[1]+3*r[16]));
    if(mode&2048)p=prior;
    if(mode&4096)p=clamp(2.*p-prior,0.,1.);
    if(mode&8192)p=clamp(.5-2.*r[4],0.,1.);
   }
   if(mode&8)p=sqrt(p);
   if(mode&128)p=min(.46,p);
   if(mode&256)p-=prior;
   chance[i][j]=p;
  }
  spent=elapsed()-before;
 }
 double value(int u,int v)const{
  return mirrored?chance[v][u]:chance[u][v];
 }
 void adjust(double f,double scale,float rebate[][505]){
  if(!(mode&1))return;
  double a=(mode&32?.037:mode&64?.15:.086)*scale*clamp((.945-f)*5.4,0.,1.);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)rebate[u][v]+=float(a*value(u,v));
 }
} pivotal;
