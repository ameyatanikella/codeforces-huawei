// Two disjoint rotations share one physical gap. For L X A | B Y R,
// L A X | Y B R installs a link from the end of X to the start of Y.
// The two cross costs are independent. The shared boundary is scored once.
struct Splice{
 struct Choice{
  int l,i;
  int tip;
  double gain,mark,weak;
  ll cost;
  int diff;
 };
 int depth=4,keep=8,length=5,axis=0,mode=0,reach=12,scan=0;
 int won=0,chainWon=0,checked=0;
 long long probes=0;
 double inv,slope,pressure,price,coin,reliefWeight=0.,cap=.55,borrow=.75;
 bool soft=false;
 int model=0;
 inline double edge(int x,int y)const{
  uint32_t g=junction[x][y];
  return (g&524287)*slope-.000002*(g>>19)+(soft?relief.rebate[x][y]:0.);
 }
 inline double weak(int x,int y)const{
  if(x==N||y==N)return 0.;
  uint32_t g=junction[x][y];return res[x]+bid[y]-(g&524287)*slope+.000002*(g>>19);
 }
 void begin(const State&s,double a,double b,double c){
  price=a;pressure=b;coin=c;inv=price*INV_B;slope=.001*s.invQG;
  soft=relief.strength>0.;
 }
 inline void choose(Choice*q,int&n,Choice c){
  int t=n;
  if(n==keep){if(q[t-1].mark>=c.mark)return;--t;}
  else ++n;
  while(t&&q[t-1].mark<c.mark)q[t]=q[t-1],--t;
  q[t]=c;
 }
 // Each half can be checked and ranked separately, leaving only a
 // small cross product of compatible endpoints to evaluate.
 template<bool right>
 void side(const State&s,WindowPenalty&w,int k,int l,int i,Choice*q,int&n){
  const int a=right?k:l,b=i,d=right?l:k;
  if(a<0||d>N||a>=b||b>=d)return;
  if(!w.freeAll&&(w.HIK[a]+d-b>8||w.LOK[b]+b-a>8))return;
  int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[d-1];
  int p=s.p[a],r=s.p[b],t=d==N?N:s.p[d];
  int u=right?r:y;
  ll dc=(s.PO[d]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[b]-s.PO[a]);
  double gain=(right?edge(y,t)-edge(z,t):edge(x,r)-edge(x,p))+edge(z,p)-edge(y,r)-dc*inv;
  double bad=model?max(weak(z,p),right?weak(y,t):weak(x,r)):0.;
  double score=gain+(right?bid[u]:res[u])+(model?.45*bad:0.);
  Move m;m.a=a;m.b=b;m.c=d-1;m.dC=dc;
  double cutoff=n==keep?q[keep-1].mark:-1e10;
  int old=w.before(m);
  if(score+pressure*old<=cutoff)return;
  int diff=w.delta(s,m,old,[&](int x){return score-pressure*x<=cutoff;});
  if(diff==w.forbidden||score-pressure*diff<=cutoff||!precedenceBlock(s,m))return;
  choose(q,n,{l,i,u,gain-pressure*diff,score-pressure*diff,bad,dc,diff});
 }
 bool close(State&s,WindowPenalty&w,int k,Choice*x,int l,Choice*y,int r,bool exact){
  if(!l||!r)return false;
  probes+=l*r;
  int a=s.p[k-1],b=s.p[k];
  double stay=edge(a,b);
  double best=0;int m=-1,n=-1;
  for(int i=0;i<l;i++)for(int j=0;j<r;j++){
   auto &f=x[i];auto&h=y[j];
   double gain=coin+f.gain+h.gain+edge(f.tip,h.tip)-stay;
   if(model&&gain<=0){
    double weak0=max({f.weak,h.weak,weak(f.tip,h.tip)});
    gain+=min(cap*scal,borrow*weak0);
    if(gain<=0)continue;
    gain-=cap*scal;
   }
   if(gain<=best&&!(m<0&&model))continue;
   if(f.cost+h.cost+s.cost>B)continue;
   best=gain;m=i;n=j;
  }
  if(m<0)return false;
  ++checked;
  Choice&f=x[m];Choice&h=y[n];
  Move first,second;
  first.a=f.l;first.b=f.i;first.c=k-1;deltaBlock(s,first);
  second.a=k;second.b=h.i;second.c=h.l-1;
  ll cost=s.cost,gi=s.Gi,ei=s.Ei;
  array<ll,3> key={cost,gi,ei};
  double bonus=relief.add(s,first);
  turn(s,w,first,f.diff);deltaBlock(s,second);
  bonus+=relief.add(s,second);
  double room=coin+bonus-price*(f.cost+h.cost)*INV_B-.000002*(first.dEi+second.dEi)
             +dlogqFast(gi*.001,1./max(1.,Qsum+gi*.001),.001*(first.dGi+second.dGi))-pressure*f.diff;
  int pay=h.diff;
  if(exact)room=logq(s.G+second.dGi*.001)-logq(gi*.001)
      -.000002*(first.dEi+second.dEi)-price*(f.cost+h.cost)*INV_B+coin-pressure*f.diff;
  if(room>pay*pressure+1.e-12&&!tide.avoid(s,second,room)){
   turn(s,w,second,pay);won++;return true;
  }
  if(model&&!exact&&room>pay*pressure-cap*scal){
   prevDepth=layers;oldKey[layers]=key;retried=false;
   int p[3]={first.a,first.a+k-first.b,k};
   for(int i=0;i<3;i++)tails[layers][i]=s.at(p[i]-1),heads[layers][i]=s.at(p[i]);
   if(chainStep(s,w,second,room,price,pressure,layers-1)){chainWon++;return true;}
  }
  Move inv;inv.a=f.l;inv.b=f.l+k-f.i;inv.c=k-1;
  inv.dC=-first.dC;inv.dGi=-first.dGi;inv.dEi=-first.dEi;
  turn(s,w,inv,-f.diff);return false;
 }
 bool wide(State&s,WindowPenalty&w,int k,int span){
  Choice x[64],y[64];int n=0,m=0;
  for(int i=k-1;i>=max(1,k-span);--i)
   for(int j=max(0,i-length);j<i;j++)side<false>(s,w,k,j,i,x,n);
  for(int i=k+1;i<min(N,k+span+1);i++)
   for(int j=i+1;j<=min(N,i+length);j++)side<true>(s,w,k,j,i,y,m);
  return close(s,w,k,x,n,y,m,true);
 }
 bool pivot(State&s,WindowPenalty&w,RNG&r){
  ++scan;
  int k=2+r.range(N-3);
  if((mode&4)&&BADN&&(r.next()&3)){
   int p=s.pos[BADA[r.range(BADN)]]+1;if(p>=2&&p<=N-2)k=p;
  }
  Choice x[64],y[64];int n=0,m=0;
  int a=s.p[k-1],b=s.p[k];
  for(int t=0;t<depth;t++){
   if(t<PREFN[a]){
    int j=s.pos[PREF[24*a+t]&65535];
    for(int i=j+1;i<=min(j+length,k-1);i++)side<false>(s,w,k,j,i,x,n);
   }
   if(t<nr[b]){
    int j=s.pos[invQ[b][t]]+1;
    for(int i=j-1;i>=max(k+1,j-length);i--)side<true>(s,w,k,j,i,y,m);
   }
  }
  if(mode&2){
   for(int t=0;t<2;t++){
    int i=k-1-r.range(min(k-1,reach)),j=k+1+r.range(min(N-k-1,reach));
    for(int len=1;len<=length;len++){
     side<false>(s,w,k,i-len,i,x,n);
     side<true>(s,w,k,j+len,j,y,m);
    }
   }
  }
  return close(s,w,k,x,n,y,m,false);
 }
 bool meet(State&s,WindowPenalty&w,RNG&r){
  ++scan;
  int u=r.range(N);
  if(BADN&&(r.next()&3)==1)u=BADA[r.range(BADN)];
  if(!PREFN[u])return false;
  int i=s.pos[u]+1;
  int v=PREF[u*24+r.range(min(depth,PREFN[u]))]&65535;
  if((mode&8)&&recent.count&&r.range(2))v=recent.next[u][r.range(recent.count)];
  if(v<0)return false;
  int j=s.pos[v];
  if(j-i<2)return false;
  for(int step=0;step<axis;step++){
   int k=i+1+r.range(j-i-1);
   if(mode&4){
    if(step==0)k=(i+j)>>1;
    else if(step==1)k=i+1;
    else if(step==2)k=j-1;
   }
   Choice a[64],b[64];int n=0,m=0;
   for(int l=1;l<=length;l++){
    side<false>(s,w,k,i-l,i,a,n);
    side<true>(s,w,k,j+l,j,b,m);
   }
   if(close(s,w,k,a,n,b,m,false))return true;
  }
  return false;
 }
} splice;
