int main(){
 T_START=chrono::steady_clock::now();
 long long perm=0,hit=0,trials=0,accepted=0,large=0,changed=0,guarded=0;
 auto &e=weave;
 for(int r=0;r<500;r++){
  int n=4+randomBits.range(13);
  State s=generateCase(n,r,false);
  WindowPenalty w;
  w.freeAll=false;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);for(int i=0;i<n;i++)w.prefix[i+1]=0;
  for(int j=0;j<256;j++)shock[randomBits.next()&65535]=randomBits.range(64)*.03;
  for(int z=0;z<5;z++){
   ++trials;
   int l=e.l=randomBits.range(n-3),b=e.r=l+3+randomBits.range(n-l-2);
   int m=e.m=min(b-l,3+randomBits.range(6));
   int k=e.k=min(m,2+randomBits.range(5));
   vector<int> inner;
   for(int i=l+1;i<b;i++)inner.push_back(i);
   shuffle(inner.begin(),inner.end(),shuffler);
   e.cut[0]=l;e.cut[m]=b;
   for(int i=1;i<m;i++)e.cut[i]=inner[i-1];
   sort(e.cut+1,e.cut+m);
   for(int i=0;i<m;i++)e.members[i]=z==0?i%k:randomBits.range(k);
   B=s.cost+(z==0?0:randomBits.range(14000000));INV_B=1./B;
   unsigned seed=randomBits.next();
   double price=.74+.01*randomBits.range(172),pressure=(z%2?.000025:.0001),noise=(z==4?.00065:0.);
   auto wp=z<=1?nullptr:&w;
   assert(e.prepare(s,wp,noise,seed));
   double best=-1.e100;
   vector<int> p=s.p,choice;
   int head[6]={};
   auto full=[&](){
    ++perm;
    if(!precedence(p))return -1.e100;
    int pen=checkPenalty(p,w);
    if(pen==WindowPenalty::forbidden||(!wp&&pen))return -1.e100;
    ++hit;
    ll g,c;fullGEi(p,g,c);
    double val=(g-s.Gi)*.001*s.invQG-(c-s.Ei)*.000002-price*(fullCost(p)-s.cost)*INV_B-pressure*pen;
    int u=l?p[l-1]:N;
    for(int j:choice){
     int a=s.p[e.cut[j]];val+=Pivot::jitter(noise,seed,u,a);u=s.p[e.cut[j+1]-1];
    }
    val+=Pivot::jitter(noise,seed,u,b<n?p[b]:N);
    return val;
   };
   auto visit=[&](auto&&self,int at)->void{
    if(at==b){best=max(best,full());return;}
    for(int i=0;i<k;i++)if(head[i]<e.cnt[i]){
     int j=e.list[i][head[i]++],d=at;
     for(int a=e.cut[j];a<e.cut[j+1];a++)p[d++]=s.p[a];
     choice.push_back(j);self(self,d);choice.pop_back();head[i]--;
    }
   };
   visit(visit,l);
   double original=0;
   for(int i=0;i<=m;i++){
    original+=e.link[i?i-1:m][i];
    original-=Pivot::jitter(noise,seed,e.last[i?i-1:m],e.first[i]);
    if(i<m)original-=price*INV_B*(s.PO[e.cut[i]]-s.PO[l])*e.pin[i];
   }
   double val=e.search(price,pressure)-original;
   assert(abs(val-best)<1.e-10);
   int d=l;
   for(int i=0;i<m;i++){
    int a=e.path[i];choice.push_back(a);
    assert(e.list[e.members[a]][head[e.members[a]]++]==a);
    for(int j=e.cut[a];j<e.cut[a+1];j++)p[d++]=s.p[j];
   }
   assert(d==b&&fabs(best-full())<1.e-10);
   State t=s;WindowPenalty u=w;
   double coin=z==1?.01:0.;
   double score=dlogqFast(s.G,s.invQG,[&](){ll g,h;fullGEi(p,g,h);return (g-s.Gi)*.001;}())-price*(fullCost(p)-s.cost)*INV_B-pressure*checkPenalty(p,w)+coin;
   ll g,h;fullGEi(p,g,h);score-=.000002*(h-s.Ei);
   bool ok=e.apply(t,wp?&u:nullptr,price,pressure,coin);
   if(p!=s.p)changed++;
   guarded+=p!=s.p&&fullCost(p)>B;
   assert(ok==(p!=s.p&&fullCost(p)<=B&&score>0));
   if(ok){accepted++;assert(t.p==p);assertState(t,u);assert(t.cost<=B);if(!wp)assert(validOrder(t.p));}
   else assert(t.p==s.p);
  }
 }
 for(int r=0;r<48;r++){
  int n=r%2==0?500:25+randomBits.range(140);
  State s=generateCase(n,r,false);
  WindowPenalty w;w.freeAll=false;
  for(int i=0;i<n;i++)w.multiplier[i]=4;
  w.init(s);B=s.cost+1800000000LL;INV_B=1./B;
  net.n=1;copy_n(s.p.data(),n,net.p[0]);
  for(int j=0;j<22;j++){
   e.tracks=3+j%4;e.pieces=(j%7?10+randomBits.range(10):32);e.style=j%5;
   e.drive(s,&w,randomBits,1.,.000008,.001);
   assertState(s,w);assert(s.cost<=B);large++;
  }
 }
 printf("Verified %lld queue programs, %lld outcomes with %lld feasible, %lld changed optima, %lld blocked by budget, %lld applied, %lld large checks.\n",trials,perm,hit,changed,guarded,accepted,large);
}
