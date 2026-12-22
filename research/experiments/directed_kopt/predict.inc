struct Forecast{
 int method=0,calls=0;
 Ranker r;
 double spent=0,blend=0;
 float model[505][505];
 bool enabled=false;
 void compute(const State&s){
  enabled=false;
  if(!method)return;
  auto t0=elapsed();r.update(s);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)if(weight[u][v]>-1.e3){
   auto p=r.measure(s,u,v);
   auto f=p.f;
   double fitted=0;
   for(int h=0;h<NF;h++)fitted+=f[h]*COEFF[h];
   double simple=5*(f[3]-.42*f[9]-.6*f[25]-.12*f[16]-.19*f[17]+.14*f[18]-.24*f[15]);
   double hk=5*(-r.alpha.gap[u][v]-.17*r.alpha.price(u,v));
   model[u][v]=(method&32?simple:method&64?hk:fitted);
  }
  blend=method&1?.45:method&2?.85:method&4?.16:0.;
  ++calls;enabled=true;spent+=elapsed()-t0;
 }
 double key(int u,int v,bool back){
  double orig=weight[u][v]-alpha*(back?res[u]:bid[v]);
  if(orig< -1.e3||!enabled||(back?method&8:method&16))return orig;
  double amount=method&128?.33:method&256?1.:.69;
  return orig*(1-amount)+amount*(.18*r.unit*model[u][v]);
 }
} forecast;
