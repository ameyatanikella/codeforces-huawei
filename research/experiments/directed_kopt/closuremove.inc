// Contract a requested join. Solve a nested family of order-ideal cuts
// on the remaining runs. A prerequisite forces a source-side job to
// keep all of its ancestors. The exact cost of inverting a pair is an
// arc capacity when nonnegative. Linearize negative crossings and reward
// continuity. Only a fully repriced feasible order can replace the walk.
struct ClosureMove{
 int mode=0,L,H,core[18],n,own[505],first,last;
 int beg[505],end[505],tag[505],job[505];
 ll out[505],rate[505];double tax0[505];
 long calls=0,ready=0,cuts=0,legal=0,edits=0,won=0,records=0,audit=0,bruted=0;
 double spent=0;
SELECTION
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++calls;
  if(!select(s,r))return false;
  ll oc=0,pc=0;
  int low=N,high=-1;
  for(int k=L;k<H;k++)own[s.p[k]]=-1;
  for(int j=0;j<n;j++){
   int u=core[j];
   low=min(low,s.pos[u]);high=max(high,s.pos[u]);
   for(int k=0;k<j;k++)if(isAnc(core[k],u))return false;
   oc+=O[u];pc+=PIN[u];own[u]=-2;
  }
  int m=0,t=0;
  int width=(mode&1)?1:(mode&2)?6:3;
  for(int k=L;k<H;k++){
   int u=s.p[k];if(own[u]==-2)continue;
   bool split=!m||k==L||own[s.p[k-1]]<0||k>=beg[m-1]+width;
   if(!split&&r.range(4)==0)split=true;
   if(split){beg[m]=k;out[m]=rate[m]=0;tag[m]=0;++m;}
   int a=m-1;end[a]=k+1;out[a]+=O[u];rate[a]+=PIN[u];
   own[u]=a;job[t++]=u;
   // Earlier jobs already assigned to the right force their entire
   // successor runs to that side. Reject a contradictory contraction
   // before the max flow can pay for a broken dependency.
   for(int x:pred[u])if(s.pos[x]>=L&&own[x]>=0)tag[a]|=tag[own[x]]&2;
   for(int c=0;c<n;c++){
    if(isAnc(core[c],u))tag[a]|=1;
    if(isAnc(u,core[c]))tag[a]|=2;
   }
   if(tag[a]==3)return false;
  }
  if(m<2||m>(mode&4?144:76))return false;
  ++ready;
  int S=m,T=m+1;
  Dinic flow(m+2);
  struct CostArc{int a,b;double cap;};
  vector<CostArc> ledger;
  auto add=[&](int a,int b,double cap){
   if((mode&65536)&&m<=11)ledger.push_back({a,b,cap});
   flow.add(a,b,cap);
  };
  const double inf=1.e6;
  double money=price*INV_B/scal,center=(mode&16)?low+(high-low+1)*r.uni():.5*(low+high+1);
  double slope=(mode&32?1.6:mode&64?.06:.45)/(H-L);
  int count=mode&128?1:mode&256?7:3;
  double step=(mode&512?.55:.18)/max(1,count-1);
  for(int i=0;i<m;i++){
   int length=end[i]-beg[i];
   double offset=(beg[i]+end[i])*.5-center;
   tax0[i]=(out[i]*pc-oc*rate[i])*money+length*(slope*offset+.5*(count-1)*step);
   if(mode&1024)tax0[i]+=.064*(r.uni()-.5)*length;
   for(int k=beg[i];k<end[i];k++){
    int u=s.p[k];
    for(int x:pred[u])if(s.pos[x]>=L&&own[x]>=0&&own[x]!=i)add(i,own[x],inf);
    double push=max(0.,lo[u]-center+.5*n),pull=max(0.,center+.5*n-hi[u]);
    tax0[i]+=.035*clamp(push-pull,-12.,12.);
   }
   if(tag[i]&1)add(S,i,inf);
   if(tag[i]&2)add(i,T,inf);
   if(i&&!(mode&2048)){
    int a=s.p[end[i-1]-1],b=s.p[beg[i]];
    double x=sv(a,b)*s.invQG-.002*rv(a,b)-res[a]-bid[b];
    double penalty=(mode&4096?.96:.51)*clamp(.22+x/scal,.0,.5);
    if(penalty>0){add(i-1,i,penalty);add(i,i-1,penalty);}
   }
   for(int j=0;j<i;j++){
    double cross=(out[i]*rate[j]-out[j]*rate[i])*money;
    if(cross>0)add(i,j,cross);
    else if(!(mode&8192))tax0[j]-=.5*cross,tax0[i]+=.5*cross;
   }
  }
  for(int i=0;i<m;i++)if(tax0[i]>0)add(i,T,tax0[i]);else add(S,i,-tax0[i]);
  double best=-coins[r.next()&4095]/invT,old=BEST_F;
  int bestPay=-1,size=-1;
  vector<int>q=s.p,p;vector<char>prior;
  for(int it=0;it<count;it++){
   if(it)for(int j=0;j<m;j++)add(S,j,step*(end[j]-beg[j]));
   if(flow.flow(S,T)>inf*.5)break;
   auto side=flow.sourceSide(S);
   int total=0;bool valid=true;
   for(int j=0;j<m;j++){
    if(side[j])++total;
    if(side[j]?(tag[j]&2):(tag[j]&1))valid=false;
   }
   if(mode&65536){
    if(it)for(int j=0;j<m;j++)if(prior[j]&&!side[j])abort();
    prior=side;++audit;
    if(m<=11&&bruted<400){
     ++bruted;
     // Compare the selected cut with every subset using the original capacities.
     auto priceOf=[&](int mask){
      auto put=[&](int x){return x==S||(x!=T&&(mask>>x&1));};
      double sum=0;
      for(auto e:ledger)if(put(e.a)&&!put(e.b))sum+=e.cap;
      return sum;
     };
     int z=0;for(int j=0;j<m;j++)z+=side[j]<<j;
     double val=priceOf(z);
     for(int h=0;h<(1<<m);h++)if(priceOf(h)<val-1.e-7)abort();
    }
   }
   if(!valid)break;
   if(total==size)continue;
   ++cuts;size=total;
   int k=L;
   for(int i=0;i<t;i++)if(side[own[job[i]]])q[k++]=job[i];
   for(int i=0;i<n;i++)q[k++]=core[i];
   for(int i=0;i<t;i++)if(!side[own[job[i]]])q[k++]=job[i];
   int paid=0;
   for(int i=L;i<H;i++){
    int d=w.distance(q[i],i);
    if(d>8){paid=-1;break;}
    paid+=d*w.multiplier[q[i]];
   }
   if(paid<0)continue;
   ++legal;
   Move d;ll offset=s.PO[L];
   double bonus=0;
   for(int i=L;i<=H;i++){
    int a=i==L?first:q[i-1],b=i==H?last:q[i];
    int x=i==L?first:s.p[i-1],y=i==H?last:s.p[i];
    unsigned A=junction[a][b],B0=junction[x][y];
    d.dGi+=int(A&524287)-int(B0&524287);
    d.dEi+=int(A>>19)-int(B0>>19);
    if(relief.strength)bonus+=double(relief.rebate[a][b])-relief.rebate[x][y];
    if(i<H){d.dC+=(offset-s.PO[s.pos[b]])*PIN[b];offset+=O[b];}
   }
   int pay=paid-(w.total?w.prefix[H]-w.prefix[L]:0);
   if(mode&65536){
    State ref;ref.init(q);if(k!=H||s.cost+d.dC!=ref.cost||s.Gi+d.dGi!=ref.Gi||s.Ei+d.dEi!=ref.Ei)abort();
    int test=0;for(int u=0;u<N;u++){
     for(int v:pred[u])if(ref.pos[v]>=ref.pos[u])abort();
     test+=w.distance(u,ref.pos[u])*w.multiplier[u];
    }
    if(test!=w.total+pay)abort();
   }
   double val=deltaF(s,d,1,price)+bonus-pressure*pay;
   if(val>best){best=val;bestPay=pay;p=q;}
  }
  if(p.empty())return false;
  ++won;for(int i=L;i<H;i++)edits+=s.p[i]!=p[i];
  s.init(p);
  if(!w.freeAll){Move m;m.a=L;m.c=H-1;w.update(s,m,bestPay);}
  tide.record(s);if(!w.total)offerBest(s);records+=BEST_F>old+1.e-12;
  return true;
 }
} cutMove;
