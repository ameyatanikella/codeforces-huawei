// Rebuild every possible placement in full, using independent erase/insert
// operations and direct rescoring of the resulting order.
#define USE_DRIVER
#include "../v36/audit36.cpp"
static Parcel solver;
static long gaps43,open43,multi43,budgets43,charged43,accepted43;
static void inspect43(State before,WindowPenalty w,double invT,double price,double pressure){
 auto s=before;
 auto record=BEST.p;
 bool ok=solver.drive(s,w,randomBits,invT,price,pressure,1.e6);
 assert(!log43.empty());
 auto expected=before.p,base=before.p;
 vector<int> carry(base.begin()+start43,base.begin()+start43+len43);
 base.erase(base.begin()+start43,base.begin()+start43+len43);
 bool visited[505]={};
 double threshold=floor43;
 int accepted=-1;
 auto value=[&](int u,int v){return v==N?0.:sv(u,v)*before.invQG-.002*rv(u,v);};
 int old=checkPenalty(before.p,w);charged43+=old!=0;
 for(int pass=0;pass<(int)log43.size();pass++){
  auto event=log43[pass];
  RNG stream(event.seed);
  for(int u:carry){assert(!visited[u]);visited[u]=true;}
  int n=base.size(),len=carry.size();
  double best=-1.e50,open=-1.e50,picked=-1.e50,ejected=-1.e50;
  for(int i=0;i<=n;i++){
   auto p=base;
   p.insert(p.begin()+i,carry.begin(),carry.end());
   if(!precedence(p))continue;
   bool legal=true,compatible=true;
   int pen=0;
   double guide=-price*fullCost(p)/B;
   for(int j=0;j<N;j++){
    int u=p[j],d=max({0,lo[u]-j,j-hi[u]});
    pen+=w.multiplier[u]*d;
    if(j)guide+=value(p[j-1],u);
    if(d>8){legal=false;if(i<=j&&j<i+len)compatible=false;}
   }
   guide-=pressure*pen;
   if(!compatible)continue;
   if(legal&&(pass||i!=start43)){
    ++gaps43;
    best=max(best,guide);
    if(i==event.gap){
     picked=guide;
     if(fullCost(p)>B){++budgets43;}
     else if(p!=before.p){
      if(!pen&&scoreF(p)>scoreF(record))record=p;
      double gain=scoreF(p)-before.F()-(price-1.)*(fullCost(p)-before.cost)*INV_B-pressure*(pen-old);
      if(gain>threshold)threshold=gain,expected=p,accepted=pass;
     }
    }
   }
   if(pass==solver.depth)continue;
   // The provisional score keeps the removed run's internal edges and
   // nominal bill but ignores its windows and replaces its two end links.
   for(int j=i+1;j<=n&&j-i<=min(solver.width,N-1);j++){
    int y=base[j-1];if(visited[y])break;
    if(solver.equal&&j-i!=len)continue;
    ++open43;
    int c=j==n?N:base[j],t=carry.back(),v=base[i];
    double q=guide-value(t,v)-value(y,c)+value(t,c)+solver.credit*(res[y]+bid[v]);
    for(int k=i+len;k<j+len;k++){
     int u=p[k];q+=pressure*w.multiplier[u]*max({0,lo[u]-k,k-hi[u]});
    }
    q+=solver.noise/invT*shock[stream.next()&65535];
    open=max(open,q);
    if(i==event.next&&j-i==event.len)ejected=q;
   }
  }
  assert(abs(best-picked)<1.e-10&&abs(open-ejected)<1.e-10);
  assert((event.next<0)==(pass+1==(int)log43.size()));
  if(event.next>=0){
   auto pos=base.begin()+event.next;
   vector<int> take(pos,pos+event.len);
   pos=base.erase(pos,pos+event.len);
   base.insert(pos,carry.begin(),carry.end());
   carry.swap(take);
  }
 }
 assert(ok==(accepted>=0)&&s.p==expected&&record==BEST.p);
 assertState(s,w);assert(s.cost<=B&&validOrder(BEST.p)&&fullCost(BEST.p)<=B);
 multi43+=accepted>0;accepted43+=ok;
}
int main(){
 T_START=chrono::steady_clock::now();
 for(double&v:shock)v=-log(-log((.5+randomBits.range(65536))/65536.));
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 for(int test=0;test<1800;test++){
  int n=3+randomBits.range(17);
  auto s=generateCase(n,test%8,false);
  auto p=s.p;
  for(int k=0;k<2*n;k++){
   int j=randomBits.range(n-1);
   if(!isAnc(p[j+1],p[j])&&WindowPenalty::distance(p[j],j+1)<=8&&
      WindowPenalty::distance(p[j+1],j)<=8)swap(p[j],p[j+1]);
  }
  s.init(p);
  B=max(BEST.cost,s.cost);if(test%2)B*=2;
  INV_B=1./B;BEST_F=BEST.F();
  WindowPenalty w;
  for(int u=0;u<n;u++)w.multiplier[u]=4+randomBits.range(17);
  w.init(s);
  for(int k=0;k<n;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[n];
  solver.depth=randomBits.range(10);solver.width=1+randomBits.range(10);
  solver.equal=randomBits.range(2);solver.noise=test%3?.72:0.;
  solver.credit=randomBits.uni()*1.25;
  if(test&1)refreshBad(s);
  inspect43(s,w,100.+1000*randomBits.uni(),1.+randomBits.uni(),randomBits.uni()*.002);
 }
 assert(multi43>0&&charged43&&budgets43);
 printf("Parcel 1800 small chains, %ld closes, %ld open placements, %ld accepted, %ld after ejections, %ld charged starts, %ld budget rejections.\n",gaps43,open43,accepted43,multi43,charged43,budgets43);
 int calls=0,changes=0;
 for(int n:{50,87,240,497,500})for(int type=0;type<6;type++){
  auto s=generateCase(n,type,false);
  if(type&1)B=s.cost,INV_B=1./B,BEST_F=s.F();
  WindowPenalty w;
  fill_n(w.multiplier,N,4);w.init(s);
  solver.equal=type&1;solver.depth=8;solver.width=type>3?16:5;
  for(int i=0;i<60;i++){
   if(!(i%10))refreshBad(s);
   auto old=s.p;
   bool expired=i%12==0;
   bool ok=solver.drive(s,w,randomBits,1200.,1.3,.00002,expired?-1.:1.e6);
   assert(!expired||!ok);assert((s.p!=old)==ok);assertState(s,w);
   assert(s.cost<=B&&validOrder(BEST.p)&&fullCost(BEST.p)<=B);
   ++calls;changes+=ok;
  }
 }
 printf("Large routes: %d calls, %d accepted, including expired deadlines.\n",calls,changes);
}
