 CONFIG
 double charged=0;
 int episodes=0,passed=0;
 bool orientation=false,ready=false;
 unsigned walked=0;
 int active(State&s,WindowPenalty&w,RNG&r,double frac,double invT,double price,double pressure,double deadline){
  if(!plan||s.cost>B||frac<(plan&8?.08:plan&16?.50:.24)||frac>.957)return 0;
  int count=(plan&1)?18:(plan&2)?64:6;
  mode=(plan&32)?3:103;repair=(plan&64)?2:0;prob=.08;degree=10;depth=(plan&128)?51:25;
  margin=.40;kick=(plan&256)?.48:.23;
  if(!ready||mirrored!=orientation){
   orientation=mirrored;ready=true;
   q.build(s,plan&512?2:11,.60,.17);
  }
  c.win=&w;c.mult=price;c.stress=pressure;c.rebated=!(plan&1024);
  init(s,r);
  int hits=0;
  ++episodes;
  for(int i=0;i<count;i++){
   if(!(i&15)&&elapsed()>deadline)break;
   double coin=coins[r.next()&4095]*(plan&4?.38:plan&2048?1.4:.82)/invT;
   threshold=expected=-coin;
   bool result;
   if((plan&4096)&&!i&&net.n){
    int d=min(960,net.n);
    result=combine(net.p[net.n-1-r.range(d)],r.range(2)?0.:.5);
   }else{
    int root=r.range(N+1);
    if(plan&8192){
     for(int k=0;k<3;k++){
      int x=r.range(N+1);
      if(q.gap[c.out[x]][c.in[x]]>q.gap[c.out[root]][c.in[root]])root=x;
     }
    }
    result=chain(root,r.range(2));
   }
   if(!result)continue;
   if(!proposed.empty()){
    State y;y.init(proposed);
    if(y.cost<=B&&!tide.avoid(s,Move{0,0,0,0,int(y.Gi-s.Gi),int(y.Ei-s.Ei),0,y.cost-s.cost},expected)){
     AUDIT
     ++stats.wins[kind];stats.longest=max(stats.longest,order);
     s=std::move(y);
     if(!w.freeAll){
      w.init(s);
      for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
      w.total=w.prefix[N];
     }
     tide.record(s);if(!w.total)offerBest(s);
     ++hits;
    }
   }
   init(s,r);
  }
  passed+=hits;
  return hits;
 }
};
static Exchange routing;
