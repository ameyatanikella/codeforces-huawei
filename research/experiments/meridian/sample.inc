// Diagnostic only. Record a sample of actual continuations and how
// many deeper steps and rotations are required to complete them.
static RNG measureRng(1159087841);
static double stageFrac,stageHeat;
static int successes=0,seenSteps=0,chainCount=0;
static int mixLog=0;
struct Sample{
 double start=0;
 int n=0,k=0,ok0=0;
 float x[40]{};
 bool used=false;
 void record(const State&s,const WindowPenalty&w,const Move&m,int debt,double room,double pressure,double price,int depth){
  if((measureRng.next()&15)!=0||stageFrac<.065)return;
  used=true;
  int i=m.a,j=m.b,k0=m.c+1;
  int L=s.at(i-1),P=s.at(i),X=s.at(j-1),Y=s.at(j),C=s.at(k0-1),D=s.at(k0);
  auto loss=[&](int u,int v){
   if(u<0||v<0)return 0.;
   uint32_t e=junction[u][v];
   return (res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002)/scal;
  };
  auto refund=[&](int u,int v){
   if(!relief.strength||u<0||v<0)return 0.;
   return relief.rebate[u][v]/scal;
  };
  double a=loss(L,Y),b=loss(X,D),c=loss(C,P);
  double g=loss(L,P),h=loss(X,Y),u=loss(C,D);
  double A=a-refund(L,Y),B=b-refund(X,D),K=c-refund(C,P);
  double high=max({a,b,c}),low=min({a,b,c}),avg=a+b+c-high-low;
  double peak=max({g,h,u}),small=min({g,h,u}),mid=g+h+u-peak-small;
  double real=max({A,B,K}),real2=A+B+K-real-min({A,B,K});
  double fee=pressure*debt/scal;
  double money=m.dC*INV_B*price/scal;
  double give=(room-pressure*debt)/scal;
  double v=relief.add(s,m)/scal;
  double combo=give+min(pruneR,weightR*high);
  int z=0;
  auto add=[&](double a){x[z++]=float(clamp(a,-20.,20.));};
  add(stageFrac);add(stageHeat);add(depth);add(prevDepth-depth);
  add(give);add(high);add(avg);add(low);add(peak);add(mid);add(small);
  add(real);add(real2);add(combo);add(give+real);
  add(fee);add(money);add(v);add(room/scal);add(double(w.total)*pressure/scal);
  add(k0-i);add(min(k0-j,j-i));add(k0-i<=4);add(min(k0-j,j-i)==1);
  add(max(0.,real-.14));add(give-.45*fee+real);add(give+real-.4*real2);
  add(tick-dead[P][C]<timeoutR);add((trust[P]+trust[X])/32.);
  add(stageHeat>.0?give/stageHeat:0.);add(give+high);add(give-low);
  add(clamp(give+real,-.25,.25));add(high-real);add(v-peak);add(debt!=0);
  if(z!=36)abort();
  n=seenSteps;k=chainCount;ok0=successes;start=s.F();
 }
 void finish(const State&s){
  if(!used)return;
  x[36]=successes-ok0;x[37]=seenSteps-n+1;x[38]=chainCount-k+1;x[39]=float((s.F()-start)/scal);
  fwrite(x,sizeof(x),1,stderr);
 }
 struct Guard{
  Sample &p;const State&s;
  Guard(Sample&v,const State&r):p(v),s(r){}
  ~Guard(){p.finish(s);}
 };
};
