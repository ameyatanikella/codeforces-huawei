 void apply(State&s,RNG&r,double end){
  vector<int> route(N);
  double price=1.;
  while(elapsed()<end){
   int span=mode&4?5:mode&8?29:3+r.range(21);
   int width=mode&1?4:mode&2?8:6;
   int chunk=mode&16?1:mode&32?7:4;
   int policy=mode&64?1:mode&128?2:r.range(3);
   arrange(s,r,width,span,chunk,policy);
   double val=solve(s,route,end,price);
   if(val<=bad/2)break;
   CHECK
   if(!validOrder(route))continue;
   if(fullCost(route)>B)price=min(32.,price*1.2);
   else{
    price=max(1.,price*.91);
    if(scoreF(route)>s.F()+1.e-12){
     GAIN
     s.init(route);offerBest(s);
    }
   }
  }
 }
