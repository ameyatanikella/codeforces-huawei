// A route can gain on the risk factor while losing as much on the
// token bill. Compare the live route and the best legal route in log
// score coordinates. Tilt the search along a direction of exchange
// between the factors, removing their common improvement component.
struct Trade{
 int plan=0;
 double money=0,risk=0;
 int calls=0;
 double billScale=0,riskScale=0;
 void set(const State&s,double f,RNG&r){
  money=risk=0;
  if(!plan||BEST.p.empty())return;
  double z[]={logq(BEST.G)-logq(s.G),(s.cost-BEST.cost)*INV_B,(s.E-BEST.E)*.002};
  if(plan&1){
   int a=r.range(3),b=(a+1+r.range(2))%3;
   fill_n(z,3,0.);z[a]=1;z[b]=-1;
  }
  if(plan&2)z[0]=z[1]=0,z[2]=1;
  if(plan&4)z[0]=z[2]=0,z[1]=1;
  if(plan&8)z[0]=0,z[1]=-1,z[2]=1;
  if(plan&16){
   double a=(f*2.-.85)*6.283185;
   for(int i=0;i<3;i++)z[i]=cos(a+2.094395*i);
  }
  double scale=(plan&32?.032:plan&64?.148:plan&128?.28:.076)*(plan&256?-1.:1.);
  scale*=clamp(((plan&512?.625:plan&1024?.946:.80)-f)*6.25,0.,1.);
  double center=(z[0]+z[1]+z[2])/3.;
  for(double&x:z)x-=center;
  double q=scale/max({abs(z[0]),abs(z[1]),abs(z[2]),scal*.8});
  money=(z[1]-z[0])*q/(1.+z[0]*q);
  risk=(z[2]-z[0])*q/(1.+z[0]*q);
  if(plan&2048)money=0;
  if(plan&4096)risk=0;
  ++calls;billScale+=abs(money);riskScale+=abs(risk);
  if(risk)for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double d=.000002*(junction[u][v]>>19)*risk;
   relief.rebate[u][v]-=float(d);
  }
 }
} trade;
