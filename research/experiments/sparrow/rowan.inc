// Compare children of one internal decision before the real search
// descends. Copy the route, use the original draw and put back every
// cache entry on return. Each recursive call is deterministic.
static bool chainStep(State&,WindowPenalty&,const Move&,double,double,double,int);
struct Rowan{
 struct Point{
  float group,choice,won,levels,raw,improve,links,legal,micros,first,scale;
  float x[38];
 };
 struct Entry{Move m;double room;Point p;int tail,head;};
 Entry path[24][104];int len[24];
 int group=0,sampled=0,total=0,matched=0,success=0,admitted=0;
 RNG rng{368926311979ULL};
 FILE*out=nullptr;
 bool active=false;
 double frac=0;State root;int debt=0;
 void setup(){
  if(getenv("TRIAL_FILE"))out=fopen(getenv("TRIAL_FILE"),"wb");
 }
 void start(const State&s,const WindowPenalty&w,double f,int depth){
  active=out&&depth>0&&!(rng.next()>>40&127);
  if(!active)return;
  root=s;debt=w.total;frac=f;sampled++;
 }
 static bool same(const Move&a,const Move&b){return a.a==b.a&&a.b==b.b&&a.c==b.c;}
 void see(const State&s,const WindowPenalty&w,int g,const Move&h,
          int depth,double amount,double value,double after,
          double fee,double price,int diff,int t,double bonus,double low){
  int&n=len[depth];
  auto row=path[depth];
  for(int j=0;j<n;j++)if(same(row[j].m,h))return;
  if(n>=104)abort();
  auto&point=row[n++];point={h,amount,{}};
  int l=h.a,m=h.b,r=h.c+1;
  int i=l?s.p[l-1]:N,j=s.p[m-1],k=s.p[r-1],a=s.p[l],b=s.p[m],c=r==N?N:s.p[r];
  auto penalty=[&](int x,int y){
   if(x==N||y==N)return 0.;
   unsigned e=junction[x][y];
   return (res[x]+bid[y]-(e&524287)*s.invQG*.001+(e>>19)*.000002)/scal;
  };
  double x=penalty(i,b),y=penalty(j,c),z=penalty(k,a);
  double oldA=penalty(i,a),oldB=penalty(j,b),oldC=penalty(k,c);
  double weak=max({x,y,z}),strong=min({x,y,z}),mid=x+y+z-weak-strong;
  int tail=x==weak?i:y==weak?j:k,head=x==weak?b:y==weak?c:a;
  double keep=-low/scal;
  double prior=oldA+oldB+oldC-keep;
  unsigned id=memo.mark(s,h);auto&cell=memo.saved[id>>16];
  bool hit=cell.when&&cell.key==id&&tide.at-cell.when<4800&&amount<=cell.room+.024*scal;
  bool fail=tick-dead[a][k]<timeoutR;
  double hist=0,bad=0,seen=0,ever=0;
  for(int u=0;u<recent.count;u++){
   auto wrap=[&](int t,int h){return t<N&&recent.next[t][u]==(h==N?-1:h);};
   int sx=wrap(i,b),sy=wrap(j,c),sz=wrap(k,a);
   hist+=sx+sy+sz;bad+=wrap(tail,head);
   seen+=wrap(i,a)+wrap(j,b)+wrap(k,c);ever+=int(sx+sy+sz>=2);
  }
  double p=value/scal,q=clamp(p,-2.,0.);
  int a0=m-l,a1=r-m;
  double arr[38]={
   1.,frac,depth/12.,double(retried),q,weak,mid,strong,keep,
   prior,clamp(q+.82*weak,-.38,.38),clamp(weak-.72,-.32,.32),
   double(fail),double(hit),clamp(fee*diff/scal,-1.,1.),clamp(double(h.dC)*price*INV_B/scal,-1.,1.),
   double(t<0),double(min(a0,a1)==1),min(1.,min(a0,a1)*.1),double(r-l)/N,
   hist/16.,bad/16.,seen/16.,ever/16.,
   double(hist>bad),double(bad>0),double(w.total+diff==0),double(g==m),
   clamp((p+weak),-.18,.18),clamp((p+weak+mid),-.55,.55),
   clamp(bonus/scal,-.7,.7),double(tail==s.p[g-1]||head==s.p[g]),
   double(i==N||c==N),double(mid>.51),clamp(p,-.16,.0),
   double(tail<N&&head<N&&weight[tail][head]<-1.e6),
   after/scal,(s.F()-root.F())/scal};
  point.p.scale=scal;point.tail=tail;point.head=head;
  for(int f=0;f<38;f++)point.p.x[f]=arr[f];
 }
 struct Trace{
  bool pending=false,done=false;
  ll gain=0,loss=0,cost=0;
  int debt=0;
 };
 Trace probe(State&s,WindowPenalty&w,int depth,const Move&more,const Move&backup,double price,double fee){
  Trace result;
  int size=len[depth];if(size<2)return result;
  bool retry=retried;
  group++;
  int first=0;
  int top=0;
  while(top<size&&!same(path[depth][top].m,more))top++;
  if(top==size)abort();
  auto&best=path[depth][top];
  for(int u=0;u<size;u++){
   auto&part=path[depth][u];auto&p=part.p;
   p.group=group;p.choice=same(part.m,more)?2:same(part.m,backup)?1:0;
   p.first=u;
   // Three coordinates which are constant inside the original centered
   // regression describe how much of this alternative repeats the top choice.
   int cut[3]={part.m.a,part.m.b,part.m.c+1};
   int now[3]={more.a,more.b,more.c+1},shared=0,overlap=0;
   for(int j=0;j<3;j++)for(int k=0;k<3;k++)if(cut[j]==now[k]){
    shared++;overlap+=(cut[(j+1)%3]==now[(k+1)%3]);
   }
   p.x[0]=overlap;p.x[8]=shared;
   p.x[37]=(part.tail==best.tail)+(part.head==best.head);
   State v=s;WindowPenalty y=w;
   journal0.begin();
   auto start=chrono::steady_clock::now();
   bool ok=chainStep(v,y,part.m,part.room,price,fee,depth-1);
   p.micros=chrono::duration<double,micro>(chrono::steady_clock::now()-start).count();
   p.levels=journal0.steps;
   journal0.finish();retried=retry;
   p.won=ok;
   if(ok){
    p.raw=(v.F()-root.F())/scal;
    p.improve=(v.F()-root.F()-(price-1.)*INV_B*(v.cost-root.cost)-fee*(y.total-debt))/scal;
    p.legal=y.total==0;
    for(int k=0;k<N;k++)p.links+=root.at(root.pos[k]+1)!=v.at(v.pos[k]+1);
    if(v.cost>B||(p.legal&&!validOrder(v.p)))abort();
    success++;
   }
   if(p.choice==2){
    result={true,ok,v.Gi,v.Ei,v.cost,y.total};
    first++;admitted+=ok;
   }
   total++;
   if(fwrite(&p,sizeof(p),1,out)!=1)abort();
  }
  if(first!=1)abort();
  return result;
 }
 void check(const Trace&t,const State&s,const WindowPenalty&w,bool ok){
  if(!t.pending)return;
  if(t.done!=ok||t.cost!=s.cost||t.gain!=s.Gi||t.loss!=s.Ei||t.debt!=w.total)abort();
  matched++;
 }
 void close(long iter){
  if(!out)return;
  fclose(out);out=nullptr;
  if(matched!=group)abort();
  fprintf(stderr,"rowan %ld %d %d %d %d %d %d\n",iter,sampled,group,total,matched,success,admitted);
 }
} rowan;
