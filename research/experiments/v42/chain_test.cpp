// Independent full-route oracle for the detached-run DP.
#define USE_DRIVER
#include "../v36/audit36.cpp"
static Shuttle solver;
int main(){
 T_START=chrono::steady_clock::now();
 for(double&v:shock)v=-log(-log((.5+randomBits.range(65536))/65536.));
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 int count=0,legal=0,accepted=0,charged=0,combined=0;
 for(int test=0;test<1200;test++){
  int n=4+randomBits.range(10);
  State ref=generateCase(n,test%8,false);
  auto base=ref.p;
  for(int j=0;j<n;j++){
   int i=randomBits.range(n-1);
   if(!isAnc(base[i+1],base[i])&&WindowPenalty::distance(base[i],i+1)<=8&&
      WindowPenalty::distance(base[i+1],i)<=8)swap(base[i],base[i+1]);
  }
  ref.init(base);
  WindowPenalty w;
  for(int j=0;j<n;j++)w.multiplier[j]=4+randomBits.range(17);
  w.init(ref);
  for(int j=0;j<n;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  w.total=w.prefix[n];
  charged+=w.total>0;
  if(!(test%7))B=ref.cost,INV_B=1./B;
  int l=randomBits.range(n/4+1),h=min(l+10,n-randomBits.range(n/4+1));
  int a=l+randomBits.range(h-l),b=a+1+randomBits.range(h-a);
  solver.radius=1+randomBits.range(15);
  solver.noise=test%2?.56:0.;
  double price=1.+randomBits.uni()*2.,pressure=.00001+randomBits.uni()*.0008;
  double invT=1./(.00005+.002*randomBits.uni());
  RNG before=randomBits;
  unsigned seed=before.next();
  int coin=before.next()&4095;
  auto value=[&](const vector<int>&p){
   double z=0;
   for(int i=0;i<=n;i++){
    int u=i?p[i-1]:N,v=i<n?p[i]:N;
    if(i&&i<n)z+=sv(u,v)*ref.invQG-.002*rv(u,v);
    z+=solver.noise/invT*shock[((seed^unsigned(u*509+v))*0x9e3779b9u)>>16];
   }
   return z-fullCost(p)*price*INV_B-checkPenalty(p,w)*pressure;
  };
  // Choose a gap for insertion, and independently rotate consecutive
  // blocks on each side. All prices and checks use complete orders.
  double best=-1.e50;
  vector<int> shortOrder=base;
  shortOrder.erase(shortOrder.begin()+a,shortOrder.begin()+b);
  int end=h-b+a;
  for(int gap=l;gap<=end;gap++){
   auto enumerate=[&](auto&&self,int i)->void{
    if(i==end){
     auto p=shortOrder;
     p.insert(p.begin()+gap,base.begin()+a,base.begin()+b);
     count++;
     if(precedence(p)&&checkPenalty(p,w)!=w.forbidden){
      legal++;best=max(best,value(p));
     }
     return;
    }
    self(self,i+1);
    int bound=i<gap?gap:end;
    for(int j=i+1;j<bound&&j-i<=solver.radius;j++){
     for(int k=j+1;k<=bound&&k-j<=solver.radius;k++){
      auto o=shortOrder.begin();
      rotate(o+i,o+j,o+k);
      self(self,k);
      rotate(o+i,o+i+k-j,o+k);
     }
    }
   };
   enumerate(enumerate,l);
  }
  State s=ref;
  captured.clear();
  bool ok=solver.solve(s,w,randomBits,l,h,a,b,invT,price,pressure,1.e6);
  assert(!captured.empty()&&precedence(captured)&&checkPenalty(captured,w)!=w.forbidden);
  assert(abs(value(captured)-best)<1.e-10);
  double d=scoreF(captured)-ref.F()-(price-1.)*(fullCost(captured)-ref.cost)*INV_B
           -pressure*(checkPenalty(captured,w)-checkPenalty(base,w));
  assert(ok==(captured!=base&&fullCost(captured)<=B&&d+coins[coin]/invT>0));
  assert(s.p==(ok?captured:base));
  assertState(s,w);
  accepted+=ok;
  if(ok&&s.pos[base[a]]!=a){
   auto p=s.p;
   p.erase(p.begin()+s.pos[base[a]],p.begin()+s.pos[base[a]]+b-a);
   combined+=p!=shortOrder;
  }
 }
 assert(accepted>0&&combined>0&&charged>0);
 printf("Shuttle: 1200 exact comparisons, %d complete orders, %d feasible, %d charged starts, %d accepted, %d changed run and remainder.\n",count,legal,charged,accepted,combined);
 int calls=0,changed=0;
 for(int n:{50,87,240,497,500})for(int type=0;type<6;type++){
  State s=generateCase(n,type,false);
  if(type&1)B=s.cost,INV_B=1./B,BEST_F=s.F();
  solver.radius=type==5?15:8;
  solver.length=type==5?15:6;
  solver.span=type==5?n:80;
  WindowPenalty w;
  for(int j=0;j<n;j++)w.multiplier[j]=4+randomBits.range(17);
  w.init(s);
  for(int j=0;j<40;j++){
   if(!(j%8))refreshBad(s);
   auto old=s.p;
   bool expired=j%10==0;
   bool ok=solver.drive(s,w,randomBits,2300.,1.2,.00002,expired?0.:1.e6);
   assert(!expired||!ok);
   assert((old!=s.p)==ok&&s.cost<=B);
   assertState(s,w);
   assert(w.total!=w.forbidden&&(w.total||validOrder(s.p)));
   assert(validOrder(BEST.p)&&fullCost(BEST.p)<=B);
   calls++;changed+=ok;
  }
 }
 assert(changed);
 printf("Large routes: %d proposals, %d accepted, including tight-budget and timeout checks.\n",calls,changed);
}
