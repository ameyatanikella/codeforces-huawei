// Change the temperature along a proposed sequence of ordinary moves.
// Save only the order. Discarding a sequence rebuilds every state field.
struct Excursion{
 int period=atoi(envs("STEPS37","8192")),mode=atoi(envs("PATH37","1"));
 double enter=atof(envs("BEGIN37",".29")),leave=atof(envs("END37",".948"));
 double hot=atof(envs("HOT37","1.54")),cold=atof(envs("COLD37",".78")),chance=atof(envs("TRY37",".5"));
 double span=atof(envs("SOFT37",".31")),tranche=atof(envs("HOLD37",".28"));
 long until=0;
 vector<int>home;
 RNG r{9173281};
 double base,charge,rent0,pen0,last,work,previous;
 long long total=0,commit=0,good=0,flips=0,changes=0,deep=0;
 double gain=0,net=0;
 double energy(const State&s,const WindowPenalty&w)const{
  return logq(s.G)-rent0*s.cost*INV_B-.002*s.E-pen0*w.total;
 }
 void open(const State&s,WindowPenalty&w,long k,double f,double price,double pressure,double&inv){
  if(mode&&!until&&!(k&(period-1))&&f>=enter&&f<leave&&r.uni()<chance){
   until=k+period;home=s.p;base=inv;rent0=price;pen0=pressure;
   work=0.;charge=last=energy(s,w);
  }
  if(!until)return;
  double u=1.-(until-k-128.)/period;
  double m=mode==2?pow(hot,1.-abs(2*u-1)):u<tranche?hot:cold;
  previous=inv=base/m;
 }
 void finish(State&s,WindowPenalty&w,long k,bool end=false){
  if(!until)return;
  double e=energy(s,w);
  work+=(base-previous)*(e-last);last=e;
  if(k<until&&!end)return;
  double d=(e-charge)*base;
  double value=mode==2||mode==4?work:d;
  bool take=mode==3||value-log(max(1.e-12,r.uni()))*span*sqrt(N)>0;
  ++total;good+=d>1.e-8;gain+=d;
  int count=0;
  for(int i=1;i<N;i++)count+=s.at(1+s.pos[home[i-1]])!=home[i];
  changes+=count;
  if(take){
   ++commit;net+=d;flips+=count;deep+=count>20;
  }else{
   s.init(home);
   w.init(s);
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  until=0;
 }
};
