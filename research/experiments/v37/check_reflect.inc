int main(){
 T_START=chrono::steady_clock::now();
 long long rounds=0,links=0,pairs=0,amb=0,viol=0;
 for(int q=0;q<336;q++){
  int n=q<6?500:4+randomBits.range(82);
  // Each contest invocation has its own zero-initialized static storage.
  // propose() reads slot 0 with a mask even when there are no weak arcs.
  BADA[0]=0;
  State s=generateCase(n,q,false);
  for(int i=0;i<n;i+=4)O[i]=0;
  for(int i=1;i<n;i+=6)O[i]=50000;
  s.init(s.p);BEST=s;BEST_F=s.F();
  mirror=Mirror{};reflected=false;constantBill=0;
  WindowPenalty w;w.freeAll=false;
  int hist[505];
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  recent=LinkHistory{};memory0=Survival{};flow=Flow{};
  for(int i=0;i<12;i++){
   vector<int>p=s.p;shuffle(p.begin(),p.end(),shuffler);
   State v;v.init(p);recent.save(v);
  }
  for(int k=0;k<N;k++)hist[k]=recent.next[k][0];
  int oldhist[505];copy_n(hist,n,oldhist);
  State peak=BEST;
  prepareIncoming();initQ(12);updateCoalitions(s,randomBits);
  for(int i=0;i<n;i++){
   for(int j=0;j<n;j++)dead[i][j]=randomBits.range(2000);
  }
  // Include a current path with soft breaches and a different feasible incumbent.
  if(q%3==0)for(int v=0;v+1<N;v+=3)if(!isAnc(s.p[v+1],s.p[v]))swap(s.p[v+1],s.p[v]);
  s.init(s.p);w.init(s);
  for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];w.total=w.prefix[n];viol+=w.total>0;
  auto o=O,price=PIN;auto low=lo,high=hi;
  auto old=recent;auto e=SR;auto before=pred,after=succ;
  auto starts=ANC_BS,ends=DESC_BS;
  auto l=preferred;auto cp=s;auto op=peak;auto bi=BEST;
  double f=s.F();ll bill=s.cost;int charge=w.total;
  net.n=0;net.next=0;
  for(int i=0;i<6;i++){
   mirror.flip(s,peak,w,hist,12);rounds++;
   bool rev=i%2==0;assert(reflected==rev);
   assertState(s,w);
   assert(fullCost(peak.p)==op.cost&&fullCost(BEST.p)==bi.cost);
   assert(validOrder(BEST.p)&&validOrder(peak.p));
   assert(s.cost==bill&&s.F()==f&&w.total==charge);
   assert(ANC_BS==(rev?ends:starts)&&DESC_BS==(rev?starts:ends));
   assert(succ==(rev?before:after)&&pred==(rev?after:before));
   assert(O==(rev?price:o)&&PIN==(rev?o:price));
   for(int a=0;a<n;a++){
    assert(lo[a]==(rev?n-1-high[a]:low[a]));
    assert(hi[a]==(rev?n-1-low[a]:high[a]));
    assert(s.p[a]==cp.p[rev?n-1-a:a]);
    assert(rev?(oldhist[a]<0||hist[oldhist[a]]==a):oldhist[a]==hist[a]);
    for(int b=0;b<recent.count;b++){
     int v=old.next[a][b];assert(rev?(v<0||recent.next[v][b]==a):recent.next[a][b]==v);
    }
    for(int b=0;b<n;b++){
     assert(sr(a,b)==(rev?e[b*n+a]:e[a*n+b]));
     unsigned z=sr(a,b);
     assert(junction[a][b]==(z&131071)+((z>>17)<<19));links++;
    }
   }
   memory0.update(s);flow.observe(s,.15);net.save(s,.35);
   for(int j=0;j<n;j++){
    int a=cp.p[j];
    assert(memory0.last[a]==cp.at(j+1)&&memory0.n[a]==i+1);
    assert(net.p[i][j]==a&&flow.place[a]==j);
   }
   if(!rev)assert(constantBill==0&&l==preferred&&old.count==recent.count&&cp.p==s.p);
   // Reverse the accounting on non-incumbent permutations as well.
   for(int rep=0;rep<12;rep++){
    vector<int>p=cp.p;shuffle(p.begin(),p.end(),shuffler);
    ll c=0,ctx=L0,g=0,r=0;int last=-1;
    for(int a:p){
     c+=price[a]*ctx+o[a]*POUT[a];ctx+=o[a];
     if(last>=0){unsigned v=e[last*n+a];g+=v&131071;r+=v>>17;}
     last=a;
    }
    if(rev)reverse(p.begin(),p.end());
    assert(fullCost(p)==c);
    ll gain,risk;fullGEi(p,gain,risk);assert(gain==g&&risk==r);
    pairs++;
   }
  }
  if(q>=6&&q<=60){
   s=bi;BEST=s;BEST_F=s.F();
   net.n=0;flow=Flow{};memory0=Survival{};
   mirror=Mirror{};mirror.turns=4;mirror.early=q%2;mirror.begin=0.;mirror.until=.99;
   anneal(s,randomBits,elapsed()+.02,.7);
   ll g,r;fullGEi(s.p,g,r);
   assert(!reflected&&constantBill==0&&s.cost==fullCost(s.p)&&s.Gi==g&&s.Ei==r);
   assert(validOrder(BEST.p)&&fullCost(BEST.p)<=B&&BEST.cost==fullCost(BEST.p));
   for(int i=0;i<net.n;i++){
    assert(precedence(vector<int>(net.p[i],net.p[i]+N)));amb++;
   }
  }
 }
 printf("Verified %lld reversals, %lld directed links, %lld unrelated permutations, %lld soft states and %lld normalized archive rows.\n",rounds,links,pairs,viol,amb);
}
