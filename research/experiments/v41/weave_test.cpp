// Enumerate all interleavings independently and check the objective that
// chose the order, then separately check acceptance and the updated state.
#define USE_DRIVER
#include "../v36/audit36.cpp"
static Weave solver;
int main(){
 T_START=chrono::steady_clock::now();
 for(double&v:shock)v=-log(-log((.5+randomBits.range(65536))/65536.));
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 long cases=0,perms=0,legal=0,accepted=0,charged=0,improved=0,empty=0,complex=0,forbidden=0;
 int beyond=0;
 for(int z=0;z<1250;z++){
  int n=4+randomBits.range(8);
  State a=generateCase(n,z%8,false);
  auto base=a.p;
  for(int i=0;i<2*n;i++){
   int x=randomBits.range(n-1);
   if(!isAnc(base[x+1],base[x])&&WindowPenalty::distance(base[x+1],x)<=8&&WindowPenalty::distance(base[x],x+1)<=8)
     swap(base[x],base[x+1]);
  }
  a.init(base);
  WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(a);
  for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[n];charged+=w.total!=0;
  int l=randomBits.range(n/4+1),h=min(n-randomBits.range(n/4+1),l+9);
  int k=2+randomBits.range(min({5,Weave::K,h-l})-1);
  vector<int> starts(h-l);
  iota(starts.begin(),starts.end(),l);shuffle(starts.begin(),starts.end(),shuffler);
  starts.resize(k);
#ifdef CHECK_QUEUES
  sort(starts.begin(),starts.end());
#endif
  vector<vector<int>> free(k);
  vector<int> fixed;
  for(int j=0;j<k;j++){
   int x=starts[j],y=h;
   for(int t:starts)if(t>x)y=min(y,t);
   y=x+1+randomBits.range(y-x);
   solver.a[j+1]=x;solver.b[j+1]=y;
   for(int i=x;i<y;i++)free[j].push_back(base[i]);
  }
  for(int i=l;i<h;i++){
   bool keep=true;
   for(int j=1;j<=k;j++)if(solver.a[j]<=i&&i<solver.b[j])keep=false;
   if(keep)fixed.push_back(base[i]);
  }
  empty+=fixed.empty();
  const double price=1.+randomBits.uni()*2.,pressure=.00001+randomBits.uni()*.0008;
  const double invT=1./(.00005+.002*randomBits.uni());
  solver.noise=z%2?.38:0.;
#ifdef CHECK_REQUEST
  solver.tail=base[l];solver.head=base[h-1];solver.request=(z%3-1)*3.5;
#endif
  if(z%7==0)B=a.cost,INV_B=1./B;
  RNG before=randomBits;
  unsigned salt=before.next();
  int draw=before.next()&4095;
  auto evaluate=[&](const vector<int>&p){
   double ans=0;
   for(int i=0;i<=n;i++){
    int u=i?p[i-1]:N,v=i<n?p[i]:N;
    if(i&&i<n)ans+=sv(u,v)*a.invQG-.002*rv(u,v);
#ifdef CHECK_REQUEST
    if(u==solver.tail&&v==(solver.request>=0?solver.head:a.at(a.pos[u]+1)))
      ans+=solver.request/invT;
#endif
    ans+=solver.noise/invT*shock[((u*509u+v+salt)*0x9e3779b9u)>>16];
   }
   return ans-fullCost(p)*INV_B*price-pressure*checkPenalty(p,w);
  };
  vector<int> trial=base;
  double optimum=-1.e50;
  auto enumerate=[&](auto&& self,int mask,int head,int index)->void{
   if(index==h){
    perms++;
    if(!precedence(trial))return;
    if(checkPenalty(trial,w)==w.forbidden){forbidden++;return;}
    legal++;optimum=max(optimum,evaluate(trial));return;
   }
   if(head<(int)fixed.size()){
    trial[index]=fixed[head];self(self,mask,head+1,index+1);
   }
   for(int j=0;j<k;j++)if(!(mask>>j&1)){
#ifdef CHECK_QUEUES
    if(j>=2&&!(mask>>(j-2)&1))continue;
#endif
    copy(free[j].begin(),free[j].end(),trial.begin()+index);
    self(self,mask|1<<j,head,index+free[j].size());
   }
  };
  enumerate(enumerate,0,0,l);
  auto actual=a;
  captured.clear();
  bool ok=solver.solve(actual,w,randomBits,l,h,k,invT,price,pressure,1.e6);
  assert(!captured.empty()&&precedence(captured));
  if(abs(optimum-evaluate(captured))>=1.e-10){
   cerr<<"Failure "<<z<<" n/l/h/k "<<n<<" "<<l<<" "<<h<<" "<<k<<" wanted "<<optimum<<" got "<<evaluate(captured)<<endl;
   for(int x:base)cerr<<x<<" ";cerr<<endl;for(int x:captured)cerr<<x<<" ";cerr<<endl;
   for(int j=1;j<=k;j++)cerr<<solver.a[j]<<","<<solver.b[j]<<" ";cerr<<endl;abort();
  }
  double diff=scoreF(captured)-a.F()-(price-1.)*(fullCost(captured)-a.cost)*INV_B
             -pressure*(checkPenalty(captured,w)-checkPenalty(a.p,w));
  bool expected=captured!=base&&fullCost(captured)<=B&&diff+coins[draw]/invT>0;
  assert(ok==expected);
  assert(actual.p==(ok?captured:base));
  assertState(actual,w);
  int moved=0;
  for(int i=0;i<N;i++)moved+=actual.at(i+1)!=a.at(a.pos[actual.p[i]]+1);
  complex+=moved>3;
  if(moved>3&&a.cost<=B&&validOrder(base)&&!w.total&&actual.F()>a.F()){
   double bestSingle=a.F();
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
    auto inspect=[&](const vector<int>&v){
     if(validOrder(v)&&fullCost(v)<=B)bestSingle=max(bestSingle,scoreF(v));
    };
    auto alt=base;swap(alt[i],alt[j]);inspect(alt);
    for(int t=j+1;t<=n;t++){
     alt=base;rotate(alt.begin()+i,alt.begin()+j,alt.begin()+t);inspect(alt);
    }
   }
   if(actual.F()>bestSingle+1.e-10){
    if(!beyond){
     printf("Case %d, before %.10f, best single swap or block relocation %.10f, joint %.10f. Log objective.\n",z,a.F(),bestSingle,actual.F());
     for(auto &route:{base,actual.p}){for(int u:route)printf("%d ",u);puts("");}
    }
    ++beyond;
   }
  }
  accepted+=ok;improved+=ok&&diff>0;
  ++cases;
 }
 assert(cases==1250&&perms>25000&&charged>100&&complex>0);
 printf("Cases %ld, complete interleavings %ld, precedence and window checks passed %ld, over-distance limit %ld, charged starts %ld, no fixed jobs %ld.\n",cases,perms,legal,forbidden,charged,empty);
 printf("Accepted %ld, improving %ld, changed more than three successors %ld.\n",accepted,improved,complex);
 printf("Legal improvements beyond every single swap and block relocation from a legal start %d.\n",beyond);
 static Weave fresh;
 solver=fresh;
 int drives=0,changed=0;
 for(int n:{50,87,240,497,500})for(int type=0;type<6;++type){
  State a=generateCase(n,type,false);
  if(type&1)B=a.cost,INV_B=1./B,BEST_F=a.F();
  scal=.001+38*min(.01,a.invQG);
  WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(a);
  for(int i=0;i<60;i++){
   if(i%12==0)refreshBad(a);
   auto old=a.p;
   bool expired=i%13==0;
   bool ok=solver.drive(a,w,randomBits,2200.,1.2,.00002,expired?0.:1.e6);
   assert(!expired||!ok);
   assert((a.p!=old)==ok&&a.cost<=B);
   assertState(a,w);
   assert(w.total!=w.forbidden&&(w.total||validOrder(a.p)));
   assert(validOrder(BEST.p)&&fullCost(BEST.p)<=B);
   drives++;changed+=ok;
  }
 }
 assert(changed>0);
 printf("Large routes, 50 through 500 agents. %d calls, %d accepted.\n",drives,changed);
}
