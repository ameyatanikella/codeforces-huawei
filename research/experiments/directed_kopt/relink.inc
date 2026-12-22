// Relink two orders. Contract each path shared by both orders. Insert a
// target arc and one or two compatible cuts in the order being edited.
// All exchanged endpoints are exposed, so the number of common links
// increases strictly. Contractions are rebuilt after each exchange.
struct Relink{
 int mode=0,head[505],from[505],cuts[506],num[506],remain;
 long long attempts=0,calls=0,checked=0,steps=0,admitted=0,promotions=0,better=0;
 int longest=0,jump=0;
 double spent=0;
 State path,answer;
 WindowPenalty win;
 void prepare(const State&goal){
  for(int i=0;i<=N;i++){
   int a=i?goal.p[i-1]:N,b=i<N?goal.p[i]:N;
   head[a]=b;from[b]=a;
  }
 }
 int tail(int i){return i?path.p[i-1]:N;}
 int tip(int i){return i<N?path.p[i]:N;}
 int cutAfter(int u){return u<N?path.pos[u]+1:0;}
 int cutBefore(int v){return v<N?path.pos[v]:N;}
 int gaps(){
  int n=0;
  for(int i=0;i<=N;i++){
   num[i]=-1;
   if(head[tail(i)]!=tip(i)){
    num[i]=n;cuts[n++]=i;
   }
  }
  return n;
 }
 void validate(int n){
  if(!(mode&65536))return;
  ++checked;
  if(path.cost!=fullCost(path.p)||path.cost>B||remain>=n)abort();
  ll gain,risk;fullGEi(path.p,gain,risk);
  if(gain!=path.Gi||risk!=path.Ei)abort();
  int debt=0;
  for(int i=0;i<N;i++){
   int x=path.p[i];
   if(path.pos[x]!=i||win.distance(x,i)>8)abort();
   for(int p:pred[x])if(path.pos[p]>=i)abort();
   debt+=win.multiplier[x]*win.distance(x,i);
   if(win.total&&win.prefix[i+1]!=debt)abort();
  }
  if(debt!=win.total)abort();
 }
 double eval(const State&s,int debt,double price,double pressure){
  double m=s.F()-s.cost*INV_B*(price-1.)-debt*pressure;
  if(relief.strength&&!(mode&32))
   for(int k=1;k<N;k++)m+=relief.rebate[s.p[k-1]][s.p[k]];
  return m;
 }
 // The second parent may be an infeasible live walk. The goal acts
 // only as an arc list. Every installed child has its own checks.
 bool run(State&live,WindowPenalty&w,const State&goal,RNG&r,double price,double pressure,double invT,bool flip=false){
  if(!mode||goal.p.empty())return false;
  ++calls;
  win=w;
  auto rebuild=[&](const State&s,WindowPenalty&t){
   if(t.freeAll)return;
   t.init(s);t.prefix[0]=0;
   for(int k=0;k<N;k++)t.prefix[k+1]=t.prefix[k]+t.D[k];
   t.total=t.prefix[N];
  };
  if(flip){path=goal;prepare(live);rebuild(path,win);}
  else{path=live;prepare(goal);}
  double init=eval(live,w.total,price,pressure),record=BEST_F;
  double top=init-(mode&64?coins[r.next()&4095]/invT:0.);
  int kept=0,seed=remain=gaps();
  double temp=mode&4?(.55/invT):mode&8?(1.5/invT):0.;
  auto rebate=[&](int a,int b){
   return relief.strength&&!(mode&32)?relief.rebate[tail(a)][tip(b)]:0.f;
  };
  int maxsteps=mode&128?128:mode&256?8:32;
  int stepsDone=0;
  for(;stepsDone<maxsteps&&remain;stepsDone++){
   double best=-(mode&512?.06:mode&1024?.18:1.20)*scal;
   Move pick;int pay=0;
   auto priceMove=[&](const Move&m,double bonus,int count){
    ++attempts;
    double merit=deltaF(path,m,1,price)+bonus;
    if(mode&16)merit+=count*.043*scal;
    if(temp)merit+=temp*(coins[r.next()&4095]-1.);
    int before=win.before(m);
    if(merit+pressure*before<=best)return;
    int cost=win.delta(path,m,before,[&](int debt){return merit-pressure*debt<=best;});
    if(cost==WindowPenalty::forbidden||merit-pressure*cost<=best)return;
    if(m.type?!fourPrec(path,m):!precedenceBlock(path,m))return;
    pick=m;best=merit-pressure*cost;pay=cost;
   };
   for(int idx=0;idx<remain;idx++){
    int i=cuts[idx],j=cutBefore(head[tail(i)]);
    int a=min(i,j),b=max(i,j);
    int lo=num[a],hi=num[b];
    if(lo<0||hi<0||a==b)continue;
    auto third=[&](int k){
     if(k<0||k>N||k==i||k==j||num[k]<0)return;
     if((a<k&&k<b)!=(i>j))return;
     Move m;
     m.a=min(a,k);m.c=max(b,k)-1;m.b=i+j+k-m.a-m.c-1;
     deltaBlock(path,m);
     double gain=rebate(i,j)+rebate(j,k)+rebate(k,i)-rebate(i,i)-rebate(j,j)-rebate(k,k);
     int common=1+(head[tail(j)]==tip(k))+(head[tail(k)]==tip(i));
     priceMove(m,gain,common);
    };
    if(!(mode&1)){
     third(cutBefore(head[tail(j)]));third(cutAfter(from[tip(i)]));
     if(i>j){
      if(lo+1<hi)third(cuts[lo+1]);
      if(lo+2<hi)third(cuts[hi-1]);
     }else{
      if(lo)third(cuts[lo-1]);
      if(hi+1<remain)third(cuts[hi+1]);
     }
    }
    if(!(mode&2)&&lo+1<hi){
     auto four=[&](int l,int c,int t,int d){
      Move m;m.type=2;m.a=l;m.b=c;m.c=d-1;m.j=t;
      int common=0;
      double bonus=0;
      auto add=[&](int u,int v){
       int x=tail(u),y=tip(v);
       common+=head[x]==y;bonus+=rebate(u,v)-rebate(u,u);
       unsigned w=junction[x][y],z=junction[x][tip(u)];
       m.dGi+=int(w&524287)-int(z&524287);m.dEi+=int(w>>19)-int(z>>19);
      };
      add(l,t);add(t,l);add(c,d);add(d,c);
      m.dC=(path.PO[d]-path.PO[c])*(path.PP[t]-path.PP[l])-(path.PP[d]-path.PP[c])*(path.PO[t]-path.PO[l]);
      priceMove(m,bonus,common);
     };
     if(hi+1<remain)four(a,cuts[lo+1],b,cuts[hi+1]);
     if(lo)four(cuts[lo-1],a,cuts[hi-1],b);
    }
   }
   if(!pick.b)break;
   ++steps;
   applyMove(path,pick);win.update(path,pick,pay);
   int old=remain;remain=gaps();validate(old);
   if(!win.total)offerBest(path);
   if(remain==0)break;
   if((mode&2048)&&seed-remain<min(8,seed/3))continue;
   double m=eval(path,win.total,price,pressure);
   if(m>top+1.e-12){
    answer=path;top=m;kept=seed-remain;
   }
  }
  longest=max(longest,seed-remain);
  if(BEST_F>record+1.e-12)++promotions;
  if(!kept)return false;
  jump=max(jump,kept);
  if(top>init)++better;
  ++admitted;
  live=answer;rebuild(live,w);
  tide.record(live);
  return true;
 }
} relink;
