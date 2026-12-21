// Training trials run on generated local inputs only. Keep the real walk's
// proposal, but on a random subset evaluate the closed gate on a copy too.
struct Teacher{
 struct Point{
  float stage,base,success,gain,length,kept,undone,micros,finalOK,price,valid;
  float x[38];
 };
 struct Pending{
  int until;
  bool direction;
  Point p;
  vector<array<short,3>> changed;
 };
 FILE*saved=nullptr;RNG aux{272727};
 vector<Pending> queue;
 int count=0,head=0;
 void start(){
  saved=fopen(getenv("TRIAL_FILE"),"wb");if(!saved)abort();
 }
 void clear(const State&s,int steps,bool all=false){
  while(head<(int)queue.size()){
   auto&v=queue[head];
   if(!all&&v.until>steps)break;
   int dir=v.direction==mirrored?1:-1;
   for(auto t:v.changed){
    int w=s.at(s.pos[t[0]]+dir);
    v.p.kept+=w==t[1];v.p.undone+=w==t[2];
   }
   if(!v.p.valid||(all&&v.until>steps))v.p.kept=-1;
   fwrite(&v.p,sizeof(Point),1,saved);head++;
  }
  if(head>1024){queue.erase(queue.begin(),queue.begin()+head);head=0;}
  if(all)fclose(saved);
 }
 int tryRoot(State&s,WindowPenalty&w,const Move&m,double coin,double price,double pressure,double raw,double frac,int depth,double bump,double grant,double invT,int step,int gateFreq,bool widen){
  if(!isfinite(raw)||raw+coin<bump-1.9*scal||!precedenceBlock(s,m))return -1;
  int old=w.before(m);
  int d=w.delta(s,m,old,[](int){return false;});
  if(d>=w.forbidden)return -1;
  int A=m.a,B0=m.b,C=m.c+1;
  int u[3]={A?s.p[A-1]:N,s.p[B0-1],s.p[C-1]};
  int v[3]={s.p[A],s.p[B0],C==N?N:s.p[C]};
  double debt[3],before[3],support[3],orig[3],max0=-1e10;
  double current=0,better=0;
  auto loss=[&](int i,int j){
   if(i==N||j==N)return 0.;
   unsigned q=junction[i][j];return (res[i]+bid[j]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  int weak=0;
  for(int t=0;t<3;t++){
   int x=u[t],y=v[(t+1)%3];
   before[t]=loss(x,v[t]);debt[t]=loss(x,y);
   if(debt[t]>max0)max0=debt[t],weak=t;
   support[t]=orig[t]=0;
   if(x==N)continue;
   for(int j=0;j<recent.count;j++){
    support[t]+=recent.next[x][j]==y;
    orig[t]+=recent.next[x][j]==v[t];
   }
   better+=support[t];current+=orig[t];
  }
  int l=(weak+1)%3,h=(weak+2)%3;
  double h0=debt[weak],h1=max(debt[l],debt[h]),h2=min(debt[l],debt[h]);
  double qo=(raw+coin)/scal,delta=qo-pressure*d/scal;
  double cost=m.dC*INV_B*price/scal;
  double gate=raw+grant>bump?1.:(frac>=origin+.01&&raw+grant+.76*h0*scal>bump?.0625*gateFreq:0.);
  double mx=max({before[0],before[1],before[2]});
  double mn=min({before[0],before[1],before[2]});
  int i=u[weak],j=v[l];
  int shift0=B0-A,shift1=C-B0;
  int length=min(shift0,shift1);
  int d0=WindowPenalty::distance(s.p[A],A+shift1);
  int d1=WindowPenalty::distance(s.p[B0],A);
  double t=1./invT/scal;
  double trial[38]={
   1.,frac,t,min(1.,coin/scal),min(2.,qo),clamp(delta,-2.,2.),
   clamp(delta+h0,-1.,1.),h0,h1,h2,clamp(delta+h0+.5*h1,-1.,1.),
   min(1.,abs(cost)),clamp(cost,-1.,1.),clamp(delta+h0,-.20,.20),
   min(1.,double(C-A)/N),min(1.,length/6.),double(length==1),mx,mn,before[weak],
   better/16.,current/16.,(support[l]+support[h])/16.,(orig[l]+orig[h])/16.,
   double(better>0),double(current>0),double(support[l]>0&&support[h]>0),
   double(i==N||j==N),clamp(pressure*d/scal,-1.,1.),
   min(1.,(d0+d1)*.20),double(w.total!=0),min(1.,pressure*old/scal),
   double(N)/500.,min(1.,(w.freeAll?0.:1.)),double(weak==2),
   double(weak==0),abs(shift1-shift0)<4?1.:0.,double(depth>0)};
  Point p{};
  p.stage=frac;p.base=gate;p.price=price;p.valid=gate>=1.||(widen&&gate>0.);
  for(int j=0;j<38;j++)p.x[j]=trial[j];
  State out=s;WindowPenalty local=w;
  prevDepth=depth;
  auto t0=chrono::steady_clock::now();
  bool ok=chainStep(out,local,m,raw+coin,price,pressure,depth);
  p.micros=chrono::duration<double,micro>(chrono::steady_clock::now()-t0).count();
  p.success=ok;
  if(!ok){fwrite(&p,sizeof(Point),1,saved);return 0;}
  p.gain=(out.F()-s.F()-(price-1)*(out.cost-s.cost)*INV_B-pressure*(local.total-w.total))/scal;
  p.finalOK=local.total==0;
  Pending row{step+32768,mirrored,p,{}};
  for(int j=0;j<N;j++){
   int a=s.at(s.pos[j]+1),b=out.at(out.pos[j]+1);
   if(a!=b)row.changed.push_back({short(j),short(b),short(a)});
  }
  row.p.length=row.changed.size();
  queue.push_back(std::move(row));
  if(!p.valid)return 0;
  s=std::move(out);w=local;tide.record(s);return 1;
 }
} teacher;
