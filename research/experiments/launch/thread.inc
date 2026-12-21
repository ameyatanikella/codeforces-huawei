// Keep one of the new seams open. Rank the next rotation by the price
// of the two links already committed and the cost of the displaced jobs.
// At every depth also consider closing all links, and undo every suffix
// beyond the best fully evaluated close.
struct Threader{
 int marks[506][506],pass=0,tests=0,moves=0,nodes=0,level=0;
 int width=6,length=5,limit=8;
 double discount=.86,scale,baseTax=1.,penalty=.06;
 int lhs(const State&s,int k){return k?s.p[k-1]:N;}
 int rhs(const State&s,int k){return k<N?s.p[k]:N;}
 static double arc(uint32_t e,double slope){return (e&524287)*slope-(e>>19)*.000002;}
 bool path(State&s,WindowPenalty&w,int cut,double price,double fee,double slack,RNG&r){
  int skip=-1,solution=0,step=0;
  Move undo[32];int undoCost[32];double remaining=slack,peak=0;
  int ban[32];++pass;
  while(step<limit){
   int u=lhs(s,cut),v=rhs(s,cut);
   int rn=u==N?0:min(width,PREFN[u]),ln=v==N?0:min(width,nr[v]);
   int rev=r.next()&1;
   double slope=.001*s.invQG;
   int shift=1+r.range(length);
   double best=-.90*scale,maxClose=peak;
   Move chosen,close;int cost=0,closeCost=0,next=0;
   double value=0;
   auto open=[&](int x,int y,uint32_t e){
    return (x==N?0.:res[x])+(y==N?0.:bid[y])-arc(e,slope);
   };
   for(int k=0;k<2*width;++k){
    bool left=(k^rev)&1;
    if((k>>1)>=(left?ln:rn))continue;
    int i=left?s.pos[invQ[v][k>>1]]+1:cut;
    int j=left?cut:s.pos[PREF[u*24+(k>>1)]&65535];
    if(i==j||i==j+1)continue;
    int a=min(i,j),b=max(i,j);
    int x=lhs(s,i),y=rhs(s,i),z=lhs(s,j),t=rhs(s,j);
    if(marks[x][y]==pass||marks[z][t]==pass)continue;
    uint32_t one=junction[x][t],del=junction[x][y]+junction[z][t];
    ll P=s.PP[j]-s.PP[i],O2=s.PO[j]-s.PO[i];
    for(int trial=0;trial<6;trial++){
     int q=trial<2?1:trial<4?2:shift;
     int l=i<j?(trial&1?b+q:a-q):(trial&1?b-q:a+q);
     if(l<0||l>N||(i>j&&(l<=a||l>=b)))continue;
     int m=lhs(s,l),n=rhs(s,l);
     if(marks[m][n]==pass)continue;
     uint32_t two=junction[z][n],three=junction[m][y],add=one+two+three,sub=del+junction[m][n];
     Move h;h.a=min(a,l);h.c=max(b,l)-1;h.b=a+b+l-h.a-h.c-1;
     h.dGi=int(add&524287)-int(sub&524287);
     h.dEi=int(add>>19)-int(sub>>19);
     h.dC=(s.PO[l]-s.PO[i])*P-(s.PP[l]-s.PP[i])*O2;
     int d=w.before(h);
     double ub=remaining+h.dGi*slope-h.dEi*.000002-h.dC*(price*INV_B);
     if(ub+fee*d<best-1.3*scale)continue;
     double def[3]={open(x,t,one),open(z,n,two),open(m,y,three)};
     int which=def[0]>def[1]?0:1;if(def[2]>def[which])which=2;
     double coupon=step+1<limit?discount*min(def[which],1.35*scale):0.;
     if(ub+fee*d+coupon<=best&&ub+fee*d<=maxClose)continue;
     int diff=w.delta(s,h,d,[](int){return false;});
     if(diff==w.forbidden)continue;
     double gain=remaining+deltaF(s,h,1,price)-fee*diff;
     if(gain<=maxClose&&gain+coupon<=best)continue;
     if(!precedenceBlock(s,h))continue;
     if(gain>maxClose)maxClose=gain,close=h,closeCost=diff;
     if(gain+coupon<=best)continue;
     best=gain+coupon;chosen=h;cost=diff;value=gain;
     int at=which==0?i:which==1?j:l;
     next=at==h.a?h.a:at==h.b?h.c+1:h.a+h.c+1-h.b;
    }
   }
   if(maxClose>peak){
    if(best<=maxClose+.10*scale||step+1==limit||!chosen.b){
     turn(s,w,close,closeCost);moves+=step+1;return true;
    }
    // A closing rotation need not be the step chosen for continuation.
    alt=close;altCost=closeCost;solution=step+1;peak=maxClose;
   }
   if(!chosen.b||step+1>=limit)break;
   Move&h=undo[step];h.a=chosen.a;h.c=chosen.c;h.b=h.a+h.c+1-chosen.b;
   h.dGi=-chosen.dGi;h.dEi=-chosen.dEi;h.dC=-chosen.dC;undoCost[step]=-cost;
   turn(s,w,chosen,cost);++step;
   for(int g:{h.a,h.b,h.c+1})if(g!=next)marks[lhs(s,g)][rhs(s,g)]=pass;
   remaining=value;cut=next;
  }
  while(step>max(solution-1,0)){--step;turn(s,w,undo[step],undoCost[step]);}
  if(!solution)return false;
  turn(s,w,alt,altCost);moves+=solution;return true;
 }
 Move alt;int altCost;
 void build(State&s,RNG&r,double end){
  if(N<50||elapsed()>=end)return;
  width=atoi(envs("BEAM","5"));length=atoi(envs("LONG","6"));
  limit=min(30,atoi(envs("DEEP","7")));discount=atof(envs("CUT",".88"));
  double heat=atof(envs("ALLOW",".035"));
  penalty=atof(envs("FINE",".06"));baseTax=atof(envs("TAX",".35"));
  scale=.001+38./QG_EST;
  prepareIncoming();initQ(10);
  WindowPenalty w;fill_n(w.multiplier,N,1);w.init(s);
  double start=elapsed(),elapsedRatio=1./max(.00001,end-start);
  int cuts[505];iota(cuts,cuts+N+1,0);
  while(elapsed()<end){
   ++level;
   for(int i=0;i<=N;i++){
    if(!(i&31)&&elapsed()>end)break;
    swap(cuts[i],cuts[i+r.range(N+1-i)]);
    double t=clamp((elapsed()-start)*elapsedRatio,0.,1.);
    double fee=scale*(t>.86?4.:penalty*(.5+t));
    double pay=1.+baseTax*max(0.,1.-1.6*t);
    if(path(s,w,cuts[i],pay,fee,scale*heat*(1.-t),r)){
     ++nodes;
     if(!w.total)offerBest(s);
     if(getenv("VERIFY")){
      State m;m.init(s.p);
      if(m.cost!=s.cost||m.Gi!=s.Gi||m.Ei!=s.Ei)abort();
      int over=0;
      for(int k=0;k<N;k++){
       int v=s.p[k];over+=w.distance(v,k);
       for(int u:pred[v])if(s.pos[u]>=k)abort();
      }
      if(over!=w.total)abort();
     }
    }
   }
  }
  if(w.total){auto q=repairToward(s.p);if(validOrder(q)&&fullCost(q)<=B)s.init(q);else s=BEST;}
  offerBest(s);if(!BEST.p.empty())s=BEST;
 }
} threader;
