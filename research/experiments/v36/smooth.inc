// Working rewards are a surrogate during the initial walk only.
// Keep input data intact. An alternate landscape may propose prefix sets,
// never an incumbent. Restore the original before a hard feasibility pass.
struct Landscape{
 vector<uint32_t> prices;
 vector<int> shifts;
 int frame=0,modes=atoi(envs("SHAPE0","0")),frames=atoi(envs("PHASES","4"));
 double stop=atof(envs("UNWIND",".68")),strength=atof(envs("WEIGHT",".65")),radius=atof(envs("LIMIT",".44"));
 double spread=atof(envs("PERT",".0")),drift=atof(envs("FLOW",".0"));
 bool hot=false;
 void begin(const State&s,double norm){
  prices.resize(SR.size());shifts.resize(SR.size());
  double Q=max(1.,double(Qsum+s.G)),scale=.001+38./Q;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   size_t i=(size_t)u*N+v;auto a=SR[i];
   double d=double(a&131071)*.001/Q-(a>>17)*.000002;
   double margin=(d-res[u]-bid[v])/scale;
   double delta=0.;
   if(modes==0)delta=max(0.,-margin-radius);
   if(modes==1)delta=-max(0.,margin-radius);
   if(modes==2)delta=clamp(margin,-radius,radius)-margin;
   if(modes==3)delta=-margin*exp(-abs(margin)/max(.05,radius));
   if(modes==4)delta=margin*exp(-abs(margin)/max(.05,radius));
   if(modes==5)delta=-clamp(tax[u][v]/scale,0.,2.);
   if(modes==6)delta=max(0.,-margin-radius)-max(0.,margin-.15);
   if(modes==7)delta=margin>0.?-margin:0.;
   if(modes==8)delta=(a>>17)*.000002/scale;
   shifts[i]=int(clamp((strength*delta+drift*d/scale)*scale*Q*1000.,-90000.,90000.));
  }
 }
 void apply(State&s,int keep,double f){
  if(f>=stop){
   if(!hot)return;
   working=SR.data();hot=false;
  }else{
   if(frame&&f<stop*frame/frames)return;
   if(!frame)begin(s,0.);
   RNG r(71625181+frame*17117);double v=1.-double(frame)/frames;frame++;
   for(size_t i=0;i<SR.size();i++){
    auto h=SR[i];int old=int(h&131071),risk=h>>17;
    int shift=shifts[i];
    if(spread)shift+=int(spread*(int(r.next()>>48)-32768));
    int g=clamp(old+int(v*shift),0,126000);
    prices[i]=g+(risk<<17);
   }
   working=prices.data();hot=true;
  }
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  initQ(keep);
 }
};
