 // Tournament selection between related continuations at the current price.
 // All contenders face the same penalties. No arcs are exchanged.
 const int litter=atoi(envs("LITTER","3")),epochs=atoi(envs("EPOCHS","2"));
 const int retain=atoi(envs("RETAIN","0")),expand=atoi(envs("EXPAND","0"));
 const double spawn=atof(envs("SPAWN",".47")),done=atof(envs("DONE",".946"));
 const double noise=atof(envs("NOISE",".75")),biasW=atof(envs("BIASW","1")),mixP=atof(envs("MIXP","1")),incT=atof(envs("INCT","1.08"));
 static State family[17];
 int used=-1,nextTest=0;
 auto tour=[&](double frac){
  if(!soft||frac<spawn||frac>=done||iters<nextTest)return;
  int h=8192*epochs;
  if(expand)h=max(8192,int(h*(1.-frac)*4+4096)&~8191);
  nextTest=iters+h;
  family[++used]=s;
  if(!used)return;
  if(used==litter){
   double best=-1e20;int parent=0;
   for(int i=1-retain;i<=used;i++){
    State&p=family[i];double dist=0;
    for(int k=0;k<N;k++)dist+=win.multiplier[p.p[k]]*WindowPenalty::distance(p.p[k],k);
    double q=p.F()-(price-1)*mixP*p.cost*INV_B-pressure*biasW*dist+noise*shock[rng.next()&65535]/invT;
    if(q>best)best=q,parent=i;
   }
   used=0;family[0]=family[parent];
  }
  s=family[0];
  win.init(s);win.prefix[0]=0;
  for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
  win.total=win.prefix[N];
  for(int i=0;i<N;i++)hist[s.p[i]]=s.at(i+1);
  refreshBad(s);updateCoalitions(s,rng);
 };
