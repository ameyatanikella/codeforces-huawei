from build import *
def m7(z):
 z=section(z,'struct GapValue{','static bool retried;', '''struct GapValue{
 double left[505],right[505];
 double get(int x,int y){
  if(mirrored)swap(x,y);
  return (left[x]+right[y])*.38*scal;
 }
 void learn(int x,int y,double price,double margin,bool did,bool full){
  if(mirrored)swap(x,y);
  double advantage=(margin+price)/scal;
  double delta=(full?.17:did?.038:-.16)-clamp(advantage*.47,-.10,.17);
  double change=clamp(delta,-.7,.45)-(left[x]+right[y]);
  left[x]+=.085*change;right[y]+=.085*change;
 }
} bank;
''')
 z=section(z,' bank.mode=35;', ' bool soft=', '')
 z=replace(z,'auto learned=[&](double value,bool live,bool all)','auto learned=[&](bool live,bool all)')
 z=replace(z,'u,v,priorCost,room,value,live,all','u,v,priorCost,room,live,all')
 z=replace(z,'learned(gain,true,true);','learned(true,true);')
 z=replace(z,'learned(best,more.b,false);','learned(more.b,false);')
 z=replace(z,'-bank.back*relief.rebate[x][y]*(relief.strength>0.)','')
 z=section(z,'  if(bank.cut){','  bool accept=key>=boundary;','')
 return z

def m9(z):
 z=section(z,'// Interleave ordinary',' long seen=0;', '''// Alternate ordinary annealing and short excursions.
// Record the best route under the price at the start of an excursion.
// Restore it when the end of the excursion loses too much.
struct CycleSearch{
 static constexpr int length=4096;
 bool running=false;
''')
 z=section(z,' void init(int m){\n  mode=m;length=', ' double mark(const State&','')
 z=replace(z,'  running=local=false;','  running=false;')
 z=replace(z,'  if((mode&32)||top<=mark','  if(top<=mark')
 z=section(z,'  if(frac<(mode&2?.29:.62)','  rate=price*INV_B;', '''  if(frac<.62||frac>=.958||!(t&length))return;
  running=true;
  r.range(N);
  if(BADN&&r.range(4)<3)r.range(BADN);
''')
 z=replace(z,'allowance=(mode&64)?0.:-log(1.-r.uni())','allowance=-log(1.-r.uni())')
 z=replace(z,'  if(!running||(mode&16))return 1.;','  if(!running)return 1.;')
 z=replace(z,'  return (mode&512)?1.19-.56*u:1.46-.91*u;','  return 1.46-.91*u;')
 for line in [' u=cycle0.pick(s,u,r);',' u=cycle0.pick(s,u,a);',' cycle0.init(9);']:z=replace(z,line+'\n','')
 return z
