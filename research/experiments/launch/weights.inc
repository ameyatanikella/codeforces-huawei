// Construct under a sequence of job weights. Larger or smaller
// transactions are temporarily repriced at both ends, then the
// exact original integer charges are restored before reconstruction.
struct Reprice{
 vector<ll> tokens,prices;
 double avgO,avgP,amount,stop;
 int phase=0,rounds;
 State real;
 void begin(){
  tokens=O;prices=PIN;
  avgO=max(1.,accumulate(O.begin(),O.end(),0.)/N);
  avgP=max(1.,accumulate(PIN.begin(),PIN.end(),0.)/N);
  amount=atof(envs("AMOUNT",".25"));stop=atof(envs("STOP",".45"));rounds=atoi(envs("ROUNDS","4"));
  real=BEST;
 }
 void change(State&s,WindowPenalty&w,bool restore){
  auto p=s.p;
  auto prev=BEST.p;
  O=tokens;PIN=prices;
  if(!prev.empty()){
   State t;t.init(prev);
   if(t.cost<=B&&(real.p.empty()||t.F()>real.F()))real=t;
  }
  if(!restore){
   double power=amount*(1.-double(phase)/rounds);
   double wo[505],wp[505],os=0,ps=0;
   for(int u=0;u<N;u++){
    double a=.5*(tokens[u]/avgO+prices[u]/avgP);
    double f=pow(clamp(a,.08,12.),-power);
    os+=wo[u]=tokens[u]*f;ps+=wp[u]=prices[u]*f;
   }
   for(int u=0;u<N;u++){
    O[u]=llround(wo[u]*N*avgO/max(os,1.));
    PIN[u]=llround(wp[u]*N*avgP/max(ps,1.));
   }
  }
  for(int u=0;u<N;u++)data0[u]={int(O[u]),int(PIN[u]),int16_t(lo[u]),int16_t(hi[u])};
  s.init(p);
  if(s.cost>B){s.init(real.p);w.total=0;w.init(s);}
  BEST.init(real.p);BEST_F=BEST.F();
  if(!w.total)offerBest(s);
  phase++;
 }
} reprice;
