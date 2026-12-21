// Co-cooling population. A ladder of replicas shares one CPU budget.
// 1 fork only, 2 temperature exchange, 3 risk exchange, 4 selective copying.
static void replicas(State &startState, RNG &rng, double deadline, int mode) {
 struct Walker {
  State s, peak;
  WindowPenalty win;
  LinkHistory hist{};
  double peakVal=-1e100;
  int age=0,id=0;
 };
 const int pop=clamp(atoi(envs("POP","3")),2,6);
 vector<Walker> w(pop);
 w[0].s=startState;
 double start=elapsed(), dur=max(1.e-9,deadline-start);
 int arcs=0;
 for(auto &row:succ)arcs+=row.size();
 unsigned shortlist=4*arcs<N?5:12;
 const double scale=.001+38*min(.01,startState.invQG);
 const double boost=initialExtraPrice(startState);
 double adj=0,span= mode==3 ? .15 : .12;
 int cnt=1,round=0,swaps=0,trials=0,births=0,trip=0,seen[6]={};
 int num=0,den=0;
 const double split=atof(envs("SPLIT","0.3"));
 for(int a=0;a<N;a++){
    BESTV[a]=-1e9;
    for(int c:preferred[a])BESTV[a]=max(BESTV[a],sv(a,c)*startState.invQG-.002*rv(a,c));
 }
 bool soft=true;
 long iters=0;
 auto harden=[&](){
   for(int k=0;k<cnt;k++)if(w[k].win.total){
     auto p=repairToward(w[k].s.p);
     if(validOrder(p)&&fullCost(p)<=B)w[k].s.init(p);else w[k].s=BEST;
     w[k].win=WindowPenalty{};
     offerBest(w[k].s);
   }
   soft=false;
 };
 for(;;round++){
   double frac=(elapsed()-start)/dur;
   if(frac>1)break;
   if(frac>=split && cnt==1){
      for(int k=1;k<pop;k++){w[k]=w[0];w[k].id=k;}
      cnt=pop;
   }
   if(soft && frac>=.85)harden();
   double pressure=soft?scale*.075*pow(2/.075,(frac/.85)*(frac/.85)):0;
   double price=1+boost*max(0.,1-1.4*frac);
   double invT=1/(scale*.38*pow(.055/.38,frac)*exp(adj));
   double beta[6],risk[6];
   int accepted=0;
   for(int k=0;k<cnt;k++){
     double offset=k-(cnt-1)*.5;
     beta[k]=invT*exp(mode==2?-offset*span:0.);
     risk[k]=(mode==3)?offset*span:0.;
     Walker &z=w[k]; State &s=z.s; auto &win=z.win;
     recent=z.hist;
     refreshBad(s);
     for(int i=0;i<8192;i++,z.age++){
       if(!(i&511)){
         int u=(z.age>>8)%N;rerank(s,u);rerank(s,(u+1)%N);
         if(!(i&4095)){
           double f=s.F();
           if(f>z.peakVal){z.peakVal=f;z.peak=s;}
           if(!(z.age&131071)){recent.save(z.peak);z.peakVal=-1e100;}
         }
       }
       Move m;
       if(!propose(s,rng,m,shortlist))continue;
       double d=deltaF(s,m,1,price)-risk[k]*m.dEi*2.e-6;
       if(soft){
        int old=win.before(m);
        double u=rng.uni();
        if(u>=fastAccept((d+pressure*old)*beta[k]))continue;
        int dw=win.delta(s,m,old);
        if(dw==WindowPenalty::forbidden||u>=fastAccept((d-pressure*dw)*beta[k]))continue;
        if(!(m.type?precedenceSwap(s,m):precedenceBlock(s,m)))continue;
        applyMove(s,m);win.update(s,dw);
       }else{
        if(d<0&&rng.uni()>=fastAccept(d*beta[k]))continue;
        if(!feasibleMove(s,m))continue;
        applyMove(s,m);
       }
       accepted++;
       if(!win.total)offerBest(s);
     }
     z.hist=recent;
   }
   iters+=8192*cnt;
   double target=1.2*.019*pow(.03,frac);
   adj=clamp(adj+clamp(.055*log(target/(accepted/(8192.*cnt)+1.e-5)),-.06,.06),-1.8,1.);
   auto score=[&](int k,int j){
     State &s=w[j].s;
     return (s.F()-(price-1)*s.cost*INV_B-risk[k]*.002*s.E-pressure*w[j].win.total)*beta[k];
   };
   if(cnt>1 && (mode==2||mode==3)){
    for(int i=(cnt==2?0:round%2);i+1<cnt;i+=2){
      double d=score(i,i+1)+score(i+1,i)-score(i,i)-score(i+1,i+1);
      trials++;den++;
      if(d>=0||rng.uni()<exp(d)){
        swap(w[i],w[i+1]);swaps++;num++;
      }
    }
    if(den>=32){
       span=clamp(span*exp(.35*(double(num)/den-.3)),.005,.45);
       num=den=0;
    }
    seen[w[0].id]=1;
    if(seen[w[cnt-1].id]==1){seen[w[cnt-1].id]=0;trip++;}
   }
   if(mode==4 && cnt>1 && !(round%48)){
     int a=0,b=0;
     for(int k=1;k<cnt;k++){
        if(score(0,k)>score(0,a))a=k;
        if(score(0,k)<score(0,b))b=k;
     }
     if(a!=b){w[b]=w[a];births++;}
   }
 }
 if(soft)harden();
 int pick=0;
 for(int k=0;k<cnt;k++)if(w[k].s.F()>w[pick].s.F())pick=k;
 recent=w[pick].hist;startState=w[pick].s;offerBest(startState);BADN=0;
 if(VERBOSE)fprintf(stderr,"rep %d %ld %d %d %.5f %d %d\n",mode,iters,swaps,trials,span,trip,births);
}
