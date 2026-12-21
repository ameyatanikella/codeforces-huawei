// Local-time penalty. Each stored contact adds a bounded, reversible amount
// to the risk at that join, in both packed representations. The incumbent
// has no charges. Delayed removal uses precisely the integer paid on arrival.
struct Annulus{
 static constexpr int H=128;
 struct Row{short u,v,h;};
 Row buf[H][505];
 int used[H]={},front=0,sz=0,live=0;
 short fee[505][505]={};
 double alpha=atof(envs("CHARGE","1.5")),begin=atof(envs("BORN",".25")),end=atof(envs("DIES",".926"));
 int mode=atoi(envs("ITEMS","0")),length=atoi(envs("DEPTH","12")),pace=atoi(envs("INTERVAL","16384"));
 int cycles=0;ll touched=0,held=0,charges=0,check=0;
 int bill(const State&s)const{
  if(!sz)return 0;
  int q=0;for(int j=1;j<N;j++)q+=fee[s.p[j-1]][s.p[j]];
  return q;
 }
 void change(State&s,int a,int b,int h){
  fee[a][b]+=h;
  SR[a*N+b]+=uint32_t(h)<<17;
  junction[a][b]+=uint32_t(h)<<19;
  if(s.pos[a]+1==s.pos[b])s.Ei+=h;
  #ifdef VERIFY_BILL
  if(fee[a][b]<0||fee[a][b]>1024||(sr(a,b)>>17)!=(junction[a][b]>>19)||(sr(a,b)>>17)>2024)abort();
  #endif
 }
 void erase(State&s){
  int j=front;
  for(int k=0;k<used[j];k++){
   auto [a,b,h]=buf[j][k];
   held+=s.pos[a]+1==s.pos[b];change(s,a,b,-h);
  }
  front=(front+1)%H;--sz;
 }
 void audit(State&s){
  s.syncGE();
  #ifdef VERIFY_BILL
  ll g,e;fullGEi(s.p,g,e);if(s.Gi!=g||s.Ei!=e)abort();
  int extra=bill(s);
  ll trueRisk=0;
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   trueRisk+=original[a][b];
  }
  if(trueRisk+extra!=s.Ei)abort();
  check++;
  #endif
 }
 #ifdef VERIFY_BILL
 int original[505][505];
 #endif
 void finish(State&s){
  if(!sz)return;
  while(sz)erase(s);
  audit(s);
  #ifdef VERIFY_BILL
  for(int a=0;a<N;a++)for(int b=0;b<N;b++)if(fee[a][b]||int(sr(a,b)>>17)!=original[a][b])abort();
  #endif
 }
 void touch(State&s,double temp,double part){
  if(length>H||length<=0)abort();
  #ifdef VERIFY_BILL
  if(!cycles)for(int a=0;a<N;a++)for(int b=0;b<N;b++)original[a][b]=sr(a,b)>>17;
  #endif
  if(sz>=length)erase(s);
  ++cycles;
  int i=(front+sz++)%H,n=0;
  double dose=temp*alpha*500000./length;
  for(int j=1;j<N;j++){
   int a=s.p[j-1],b=s.p[j];
   int h=int(dose+.5);
   if(mode==1||mode==2){
    double reward=sv(a,b)*s.invQG-2.e-6*((sr(a,b)>>17)-fee[a][b]);
    double regret=(res[a]+bid[b]-reward)/scal;
    h=int(dose*clamp(.85+(mode==1?2.4:-2.4)*regret,.05,2.)+.5);
   }else if(mode==3||mode==4){
    double d=observed.visits[a][b]/double(1+observed.n);
    h=int(dose*(mode==3?min(1.5,2-2*d):min(1.5,2*d))+.5);
   }else if(mode==5){
    int count=observed.arrivals[a][b];
    h=int(dose*clamp(25.*count/(1+observed.n),.06,1.5)+.5);
   }else if(mode==6&&fee[a][b])h=0;
   h=min(1024/length,h);
   if(h<1)continue;
   change(s,a,b,h);charges+=h;
   buf[i][n++]={(short)a,(short)b,(short)h};
  }
  used[i]=n;touched+=n;
  audit(s);
 }
} ring;
