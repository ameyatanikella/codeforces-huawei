int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 long long phases=0,paths=0,back=0,keep=0,cut=0;
 for(int z=0;z<186;z++){
  int n=z<177?8+randomBits.range(38):200+randomBits.range(301);
  State s=generateCase(n,z,false);WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  auto rebuild=[&](){
   w.init(s);
   for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[n];
  };
  auto eval=[&](double price,double pressure){
   long long g=0,e=0;
   int pen=0;
   for(int k=0;k<n;k++){
    int i=s.p[k];
    if(k){
     auto a=countArc(s.p[k-1],i);g+=a&131071;e+=a>>17;
    }
    pen+=max({0,lo[i]-k,k-hi[i]})*w.multiplier[i];
   }
   assert(w.total==pen&&s.cost==fullCost(s.p));
   return log(Qsum+g*.001)-.000002*e-price*fullCost(s.p)/double(B)-pressure*pen;
  };
  rebuild();
  Excursion x;
  x.chance=1;x.period=1024<<(z%5);
  for(int k=0;k<12;k++){
   x.mode=1+k%4;x.hot=1.15+randomBits.uni();
   auto start=s;
   double price=.82+randomBits.uni(),pressure=.000002+randomBits.uni()*.00008;
   double base=12700.+1000*k,prev=base;
   double initial=eval(price,pressure),check=0;
   int stop=x.period;
   if(k%3==2){stop=x.period/2;cut++;}
   for(int t=0;t<stop;t+=256){
    double temp=base;
    x.open(s,w,t,.53,price,pressure,temp);
    assert(x.until==x.period);
    check+=(temp-prev)*eval(price,pressure);
    prev=temp;
    for(int r=0;r<3;r++){
     int a=randomBits.range(N-1),i=s.p[a],j=s.p[a+1];
     if(isAnc(j,i)||WindowPenalty::distance(i,a+1)>8||WindowPenalty::distance(j,a)>8)continue;
     swap(s.p[a],s.p[a+1]);
    }
    auto order=s.p;s.init(order);rebuild();
    double after=eval(price,pressure);
    check+=(base-temp)*after;phases++;
    State final=s;
    RNG coin=x.r;
    bool end=t+256>=stop;
    double val=(x.mode==2||x.mode==4)?check:base*(after-initial);
    bool take=x.mode==3||val-log(max(1.e-12,coin.uni()))*x.span*sqrt(N)>0;
    x.finish(s,w,t+256,end);
    assert(abs(x.work-check)<1.e-7);
    if(!end){check-=(base-temp)*after;assert(x.until&&s.p==order);continue;}
    assert(!x.until);
    auto&ref=take?final:start;
    assert(s.p==ref.p&&s.pos==ref.pos&&s.PP==ref.PP&&s.PO==ref.PO);
    assert(s.Gi==ref.Gi&&s.Ei==ref.Ei&&s.cost==ref.cost&&s.invQG==ref.invQG);
    for(int i=0;i<N;i++){
     int u=s.p[i];assert(w.LOK[i]==lo[u]-i&&w.HIK[i]==i-hi[u]);
     assert(w.D[i]==w.multiplier[u]*WindowPenalty::distance(u,i)&&w.weight[i]==w.multiplier[u]);
     assert(w.prefix[i+1]-w.prefix[i]==w.D[i]);
    }
    assert(abs(eval(price,pressure)-(take?after:initial))<1e-9);
    if(take)keep++;else back++;
    paths++;
   }
  }
 }
 assert(back>150&&keep>150);
 cout<<"Verified "<<paths<<" paths over "<<phases<<" phases, "<<keep<<" accepted, "<<back<<" restored, "<<cut<<" shortened.\n";
}
