int main(){
 T_START=chrono::steady_clock::now();
 auto &op=cutSearch;
 for(double &x:shock)x=-log(-log((randomBits.range(1048576)+.5)/1048576.));
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 long long cuts=0,legal=0,accepted=0,disconnected=0,full=0,changed=0;
 for(int seed=0;seed<480;seed++){
  int n=5+randomBits.range(43);State s=generateCase(n,seed,false);
  if(seed%3==0&&seed%4)for(int i=1;i<n;i+=2)swap(s.p[i],s.p[i-1]);
  s.init(s.p);WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);w.freeAll=seed%4==0&&seed%3!=0;
  for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[n];
  vector<short>q(n+1);iota(q.begin(),q.end(),0);
  for(int z=0;z<159;z++){
   B=s.cost+(z%2?randomBits.range(100000000):0);INV_B=1./B;
   int len=3+randomBits.range(min(39,n+1)-2);shuffle(q.begin(),q.end(),shuffler);
   bool reverse=z%2;
   int next[505];auto at=[&](int x){return x<0||x>=n?n:s.p[x];};
   for(int a=0;a<=n;a++)next[at(a-1)]=at(a);
   for(int i=0;i<len;i++)
    next[at(q[i]-1)]=at(q[(i+(reverse?len-1:1))%len]);
   vector<int> route;
   for(int u=next[n];u!=n;u=next[u]){
    assert(int(route.size())<n);route.push_back(u);
   }
   int k=0;
   double fee=.00005,price=.42+randomBits.uni()*1.34,coin=z%5?.28:0.;
   bool want=false;double val=0;ll g=0,h=0,c=0;
   if(int(route.size())==n){
    assert(len&1);
    if(precedence(route)&&(k=checkPenalty(route,w))<w.forbidden&&(c=fullCost(route))<=B){
     legal++;fullGEi(route,g,h);
     val=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-.000002*(h-s.Ei)-price*(c-s.cost)*INV_B-fee*(k-w.total)+coin;
     want=val>0;
    }
   }else disconnected++;
   CutSearch::Plan ans{};
   bool ok=op.check(s,w,q.data(),len,reverse,price,fee,coin,ans);
   cuts++;
   assert(ok==want&&bool(ans.n)==ok);
   if(ok){
    accepted++;assert(abs(ans.val-val)<1.e-11);
    State after=s;WindowPenalty copy=w;op.commit(after,copy,ans);
    assert(after.p==route&&copy.total==k&&after.Gi==g&&after.Ei==h&&after.cost==c);
    if(copy.freeAll)copy.init(after);
    assertState(after,copy);
   }
  }
 }
 for(int trial=0;trial<20;trial++){
  int n=trial<5?500:50+randomBits.range(119);State s=generateCase(n,trial,false);
  prepareIncoming();WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4;
  w.init(s);B=s.cost+150000000;INV_B=1./B;
  for(int j=0;j<100;j++){
   op.depth=j%6==1?39:13;op.width=j%6==2?32:10;op.degree=j%5?9:12;op.dir=j%3;
   op.need=j%2?5:3;
   auto old=s.p;int total=w.total;
   bool v=op.drive(s,w,randomBits,.7,.00008,.008);
   if(!v)assert(old==s.p&&w.total==total);
   assertState(s,w);assert(s.cost<=B);full++;changed+=v;
  }
 }
 // Independently scored case saved beside this file.
 State a=generateCase(10,0,false);
 int path[]={0,8,4,7,3,6,2,5,1,9};
 fill(SR.begin(),SR.end(),0);
 for(int i=0;i<10;i++){
  O[i]=10;PIN[i]=2;POUT[i]=3;lo[i]=0;hi[i]=9;
  if(i!=9)SR[10*i+(i+1)]=60000,SR[10*path[i]+path[i+1]]=64000;
 }
 lo[9]=9;hi[0]=0;L0=100;B=100000;INV_B=.00001;Qsum=500;U=1400;
 propagateWindows();slotPrices();edgePrices(1./U);makeCandidates();initQ(12);prepareIncoming();
 a.init(a.p);WindowPenalty w;fill_n(w.multiplier,10,4);w.init(a);
 short z[]={1,8,3,5,7,2,9,4,6};CutSearch::Plan q{};
 assert(op.check(a,w,z,9,false,1,.3,0,q));
 State c=a;WindowPenalty cw=w;op.commit(c,cw,q);assert(equal(c.p.begin(),c.p.end(),path));
 int hits=0;op=CutSearch{};op.jitter=0.;op.need=9;
 for(int i=0;i<100;i++){
  c=a;cw=w;
  if(op.drive(c,cw,randomBits,1,.1,1.e-8)){
   assert(equal(c.p.begin(),c.p.end(),path));hits++;
  }
 }
 assert(hits);
 printf("Verified %lld simultaneous exchanges, %lld disconnected, %lld legal, %lld applied, %lld full searches, %lld changes, %d/100 strict witness recoveries.\n",cuts,disconnected,legal,accepted,full,changed,hits);
}
