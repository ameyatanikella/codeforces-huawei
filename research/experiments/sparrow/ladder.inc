// Development only. Measure the result of alternative admissible
// continuations at a single decision, starting each from the same
// intermediate permutation, scratch windows and original allowance.
struct Ladder{
 static constexpr int K=7;
 bool shadow=false;
 int levels=0,ordinal=0;
 double stage=0,heat=0,margin=0;
 FILE*out=nullptr;RNG aux{823743584692ULL};
 struct Option{Move m;double room,rank;int diff;int hist;};
 struct Point{
  float stage,base,success,gain,length,kept,undone,micros,finalOK,price,valid;
  float x[38];
 };
 void init(){
  if(auto file=getenv("TRIAL_FILE"))out=fopen(file,"wb");
 }
 struct Group{
  Option options[K];
  int n=0;bool active;
  void add(const Move&m,double room,double rank,int diff,bool hist){
   if(n==K&&rank<=options[K-1].rank)return;
   for(int i=0;i<n;i++){
    auto &a=options[i].m;
    if(m.a==a.a&&m.b==a.b&&m.c==a.c)return;
   }
   int j=min(K-1,n);
   while(j>0&&options[j-1].rank<rank){options[j]=options[j-1];--j;}
   options[j]={m,room,rank,diff,int(hist)};
   n=min(n+1,K);
  }
 };
 void sample(const State&s,WindowPenalty&w,const Group&g,int gap,double from,double price,double pressure,int depth);
} ladder;
static bool chainStep(State&,WindowPenalty&,const Move&,double,double,double,int);
static bool retried;
void Ladder::sample(const State&s,WindowPenalty&w,const Group&g,int gap,double from,double price,double pressure,int depth){
 if(!out||g.n<2||!depth||shadow)return;
 shadow=true;
 int keep=chronicle.slot;
 bool flag=retried;
 int id=++ordinal;
 State alt;
 // Recursion only writes levels strictly below this one. They are
 // assigned anew on every descent. The history cursor is separate.
 for(int t=0;t<g.n;t++){
  auto &o=g.options[t];auto&m=o.m;
  Point p{};
  p.stage=stage;p.base=id;p.valid=t==0;p.price=price;
  int a=m.a,b=m.b,c=m.c+1;
  int x[3]={a?s.p[a-1]:N,s.p[b-1],s.p[c-1]};
  int y[3]={s.p[a],s.p[b],c<N?s.p[c]:N};
  auto loss=[&](int i,int j){
   if(i==N||j==N)return 0.;
   unsigned q=junction[i][j];
   return (res[i]+bid[j]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  double l[3],r[3];int weak=0;
  for(int i=0;i<3;i++){
   l[i]=loss(x[i],y[(i+1)%3]);r[i]=loss(x[i],y[i]);
   if(l[i]>l[weak])weak=i;
  }
  int A=x[weak],C=y[(weak+1)%3];
  double hi=l[weak],mid=max(l[(weak+1)%3],l[(weak+2)%3]),lo0=min(l[(weak+1)%3],l[(weak+2)%3]);
  double cash=m.dC*price*INV_B/scal,debt=(o.room-pressure*o.diff)/scal;
  double orig=0,signal=0,weakSupport=0,oldMax=0,oldLow=50,fragile=0;
  for(int j=0;j<3;j++){
   int i=x[j],v=y[j],z=y[(j+1)%3];
   if(i==N)continue;
   int count=0,removed=0;
   for(int k=0;k<recent.count;k++){
    count+=recent.next[i][k]==z;
    removed+=recent.next[i][k]==v;
   }
   signal+=count;orig+=removed;
   if(j==weak)weakSupport=count;
   oldMax=max(oldMax,double(removed));oldLow=min(oldLow,double(removed));
   fragile+=trust[i];
  }
  double slack=min(1.,.25*min(b-a,c-b)),near=.01*min(c-a,100);
  double press=o.diff*pressure/scal;
  double duration=double(depth)/13;
  double deadend=caution*(tick-dead[s.p[a]][s.p[c-1]]<timeoutR);
  double cols[38]={
   1.,stage,heat,duration,debt,hi,mid,lo0,min(.7,.9*hi),o.rank/scal,
   clamp(cash,-1.,1.),clamp(press,-1.,1.),double(o.hist),slack,near,
   double(a==0||c==N),double(depth==prevDepth),double(retried),deadend,
   *max_element(r,r+3),*min_element(r,r+3),r[0]+r[1]+r[2],
   signal/16,orig/16,weakSupport/16,oldMax/16,oldLow/16,fragile/16,
   double(weak==(gap==a?0:gap==b?1:2)),double(a+1==b||b+1==c),
   double(A==N||C==N),debt+hi,min(0.,debt+hi),min(0.,debt+mid),
   double(A!=N&&C!=N&&isAnc(C,A)),from/scal,stage*debt,stage*hi};
  for(int i=0;i<38;i++)p.x[i]=float(clamp(cols[i],-8.,8.));
  alt=s;WindowPenalty trial=w;
  chronicle.slot=keep;retried=flag;levels=0;margin=0;
  bool won=chainStep(alt,trial,m,o.room,price,pressure,depth-1);
  p.success=won;p.micros=levels;p.gain=margin/scal;p.undone=t;p.finalOK=g.n;
  if(won){
   int count=0;
   for(int i=0;i<3;i++)if(x[i]!=N&&y[(i+1)%3]!=N)
    count+=alt.at(alt.pos[x[i]]+1)==y[(i+1)%3];
   p.kept=count;
   for(int i=0;i<N;i++)p.length+=s.at(i+1)!=alt.at(alt.pos[s.p[i]]+1);
  }
  fwrite(&p,sizeof(p),1,out);
 }
 shadow=false;chronicle.slot=keep;retried=flag;
}
