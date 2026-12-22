struct Marginals{
 float p[505][505];
 double cut(int i,int j)const{
  return clamp(double(exclusion.change[i][j])/Exclusion::scale,-.46,.9);
 }
 void prepare(Calendar&c,bool fitted){
  c.prepare();
  static constexpr double w[Calendar::K]={CALENDAR_WEIGHTS};
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-100.){
   auto r=c.describe(u,v);
   double a=0.;
   for(int k=0;k<Calendar::K;k++)a+=w[k]*r[k];
   p[u][v]=max(1.e-12,1./(1.+exp(-a)));
  }
  exclusion.run(c,p,fitted);
  blockFee.prepare();
 }
 Calendar::Row features(const Calendar&c,int a,int b)const{
  double prior=p[a][b],l=log((prior+1e-9)/(1.000000001-prior));
  double d=cut(a,b),r0=cut(a,exclusion.row[a]),r1=cut(exclusion.col[b],b);
  double x=(sv(a,b)*c.r-.002*rv(a,b)-res[a]-bid[b])/c.unit;
  double fee=0,amount=0,room=0,rel=0;
  if(prior>.00015||d<.25){
   auto w=blockFee(a,b);
   fee=min(1.,w.price*INV_B/c.unit);amount=min(.5,w.card*INV_B/c.unit);
   room=min(1.,(abs(c.center[a]-w.pref)+abs(c.center[b]-1-w.pref))/N);
   rel=1.;
  }
  double gap=min(5.,c.gap(a,b)),v=min(1.,tax[a][b]/c.unit);
  double t[]={1.,l,prior,sqrt(prior),d,min(d,0.),max(0.,d-.086),double(exclusion.row[a]==b),
  r0+r1,max(r0,r1),min(.12,d)*l,x,gap,v,sqrt(v),rel,fee,amount,sqrt(fee),fee*x,room,
  (O[a]*PIN[b]-O[b]*PIN[a])*INV_B/c.unit,log1p(100.*max(0.,d)),prior*fee};
  static_assert(sizeof(t)==Calendar::K*sizeof(double));
  Calendar::Row y;for(int j=0;j<Calendar::K;j++)y[j]=t[j];return y;
 }
} marginals;
