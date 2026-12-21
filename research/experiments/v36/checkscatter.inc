static Scatter probe;
static long long trials=0,orders=0,eligible=0,chosen=0,coupled=0,reversedOrder=0,larger=0;
static void checkOne(State&s,WindowPenalty&w,int L,int H,int requested,int repeat){
 int a[10]={},b[10]={},n=0;
 for(int i=L;i<H&&n<requested;){
  if(randomBits.range(4)==1&&i+1<H&&n){++i;continue;}
  int length=1+randomBits.range(min(5,H-i));
  if(repeat%4==0)length=1;
  a[n]=i;b[n]=i+length;i=b[n]+1;++n;
 }
 assert(n&&n<=10);
 bool tiny=N<=12;trials++;
 double price=.6+randomBits.range(151)*.01,pressure=repeat%3?.00005:0.,heat=repeat%2?.0002:0.;
 unsigned seed=randomBits.next();
 B=s.cost+(repeat%3==0?1000000000000LL:randomBits.range(65000));INV_B=1./B;
 double unit=INV_B*price;
 auto value=[&](const vector<int>&p){
  if(!precedence(p))return -1.e60;
  int penalty=checkPenalty(p,w);
  if(penalty==w.forbidden)return -1.e60;
  double score=-unit*fullCost(p)-penalty*pressure;
  for(int j=-1;j<N;j++){
   int x=j<0?N:p[j],y=j==N-1?N:p[j+1];
   score+=Scatter::jitter(heat,seed,x,y);
   if(x!=N&&y!=N)score+=sv(x,y)*s.invQG-.002*rv(x,y);
  }
  return score;
 };
 double old=value(s.p),best=old;
 assert(old>-1.e30);
 if(tiny){
  vector<int>fixed;
  for(int i=L,k=0;i<H;){
   if(k<n&&i==a[k])i=b[k++];
   else fixed.push_back(s.p[i++]);
  }
  vector<int>assigned(fixed.size()+1,-1);
  auto enumerate=[&](auto&&self,int f)->void{
   if(f<n){
    for(int&g:assigned)if(g<0){
     g=f;self(self,f+1);g=-1;
    }
    return;
   }
   auto p=s.p;int pos=L;
   for(int gap=0;gap<(int)assigned.size();gap++){
    int u=assigned[gap];if(u>=0)for(int v=a[u];v<b[u];v++)p[pos++]=s.p[v];
    if(gap<(int)fixed.size())p[pos++]=fixed[gap];
   }
   assert(pos==H);double v=value(p);
   ++orders;eligible+=v>-1.e30;best=max(best,v);
  };
  enumerate(enumerate,0);
 }else ++larger;
 Scatter::Result ans;
 bool ok=probe.solve(s,w,L,H,n,a,b,price,pressure,heat,seed,ans);
 assert(ok);auto p=s.p;copy_n(ans.perm,H-L,p.data()+L);
 double exact=value(p);
 if(abs(exact-old-ans.tangent)>5.e-8||ans.tangent< -1e-10||(tiny&&abs(exact-best)>1.e-9)){
  fprintf(stderr,"Scatter failure: N=%d trial=%lld n=%d L=%d H=%d old=%.15g result=%.15g actual=%.15g exact=%.15g\n",N,trials,n,L,H,old,ans.tangent,exact,best);abort();
 }
 ll g,e;fullGEi(p,g,e);
 assert(ans.m.dC==fullCost(p)-s.cost&&ans.m.dEi==e-s.Ei&&ans.m.dGi==g-s.Gi);
 assert(checkPenalty(p,w)==w.total+ans.diff);
 assert((!ans.moved)==(p==s.p));
 double v=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-.000002*(e-s.Ei)-unit*(fullCost(p)-s.cost)-pressure*ans.diff;
 if(fullCost(p)>B)assert(ans.merit< -1e30);
 else assert(abs(ans.merit-v)<1.e-10);
 if(ans.moved){
  ++chosen;coupled+=ans.moved>=3;reversedOrder+=ans.reverse>0;
  State z=s;auto u=w;Scatter::apply(z,u,ans);assert(z.p==p);assertState(z,u);
 }
}
int main(){
 T_START=chrono::steady_clock::now();
 for(int z=0;z<405;z++){
  int n=z<350?3+randomBits.range(10):z==350?500:18+randomBits.range(483);
  State s=generateCase(n,z,false);
  for(int t=0;t<3*n;t++){
   int j=randomBits.range(n-1);swap(s.p[j],s.p[j+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[j],j)>8||WindowPenalty::distance(s.p[j+1],j+1)>8)
    swap(s.p[j],s.p[j+1]);
  }
  s.init(vector<int>(s.p));
  for(double&u:shock)u=(randomBits.range(10000)-4000)*.0004;
  WindowPenalty w;w.freeAll=z%12==0;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);for(int j=0;j<n;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];w.total=w.prefix[n];
  assertState(s,w);
  for(int j=0;j<10;j++){
   int count=min(128,n),m=j%3==1?1+randomBits.range(count):count;
   int L=randomBits.range(n-m+1);
   checkOne(s,w,L,L+m,n<=12?min(4,1+randomBits.range(5)):2+randomBits.range(9),j);
  }
  B=1000000000000000LL;INV_B=1./B;
  for(int user=0;user<10;user++){
   probe.style=user%8;probe.amount=2+randomBits.range(9);probe.span=15+randomBits.range(114);
   probe.drive(s,w,randomBits,1.,.00008,1000.);assertState(s,w);
  }
 }
 printf("Checked %lld slot assignments (%lld large), %lld full permutations, %lld allowed, %lld changed, %lld moving 3+ runs, %lld changing run order, %lld walk updates.\n",trials,larger,orders,eligible,chosen,coupled,reversedOrder,probe.won);
 assert(chosen>200&&coupled>10&&reversedOrder>20&&probe.won>30);
}
