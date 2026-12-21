"""Permit a budget excess inside an unfinished sequence of rotations.
Rollback is mandatory unless the sequence repays the excess. The
final score and each transition's exact raw gain include the full cost."""
from aim import direct,linnet,b,d

def escrow(z):
 z=z.replace('static bool retried;', '''struct Escrow{
 int mode=0;
 ll started=0,attempted=0,eligible=0,closed=0,inDebt=0,paid=0,checks=0;
 double limit=0,hurdle=0,scale=0,avg=.03,hit=0,count=0,surge=0;
 bool in=false,allow=false;
 void begin(double uni){
  mode=atoi(envs("MODE","0"));scale=uni;
  limit=uni*(mode&4?.12:mode&8?.75:mode&16?3.:.36);
  hurdle=mode&32?.15:mode&64?1.5:mode&128?0.:.6;
 }
 double delta(const State&s,const Move&m,double price){
  double rem=(s.cost+m.dC-B)*INV_B;
  if(rem>limit)return -1e30;
  return dlogqFast(s.G,s.invQG,m.dGi*.001)-price*m.dC*INV_B-.000002*m.dEi;
 }
 double control(const State&s,double price,double frac){
  if(!(mode&256)||s.cost*INV_B<.91||frac>.98)return price;
  if(count>=64){
   double goal=mode&512?.005:mode&1024?.16:.04;
   avg+=.13*(hit/count-avg);
   surge=clamp(surge+(.20+surge*.6)*(avg-goal),0.,mode&2048?28.:9.);
   count=hit=0;
  }
  return price+surge;
 }
 void show(ll steps,ll ok){fprintf(stderr,"escrow %lld %lld %lld %lld %lld %lld %lld %lld %lld %.5f\\n",steps,ok,attempted,started,eligible,closed,inDebt,paid,checks,surge);}
} bank;
static bool retried;''')
 z=z.replace(' WindowPenalty win;\n State peak;',' bank.begin(scale);\n WindowPenalty win;\n State peak;')
 z=z.replace('   if(soft){\n    double u=frac/stopsoft;', '   if(soft){\n    price=bank.control(s,price,frac);\n    double u=frac/stopsoft;')
 z=z.replace('   double val=room+deltaF(s,h,1,price)+bonus;', '''   bool over=s.cost+h.dC>B;
   if(over&&(!depth||!(bank.mode&2)))continue;
   double val=room+(over?bank.delta(s,h,price):deltaF(s,h,1,price))+bonus;
   // A strictly decreasing but still over-budget move is never terminal.
   if(over)bank.inDebt++;''')
 z=z.replace('   if(gain>0){\n    if(tide.avoid', '   if(gain>0&&!over){\n    if(tide.avoid')
 z=z.replace('    gain+=min(ceiling,weightR*opt);', '''    gain+=min(ceiling,weightR*opt);
    if(over)gain-=bank.hurdle*((s.cost+h.dC-B)*INV_B);''')
 z=z.replace('  double d=deltaF(s,m,1,price);\n  if(soft){', '''  bool owed=soft&&s.cost+m.dC>B;
  if(soft){++bank.count;bank.hit+=owed;bank.attempted++;}
  if(owed)bank.started++;
  if(owed&&(m.type||!(bank.mode&1)))continue;
  double d=owed?bank.delta(s,m,price):deltaF(s,m,1,price);
  if(soft){''')
 z=z.replace('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){', '''     bank.eligible+=owed;bank.checks++;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      if(s.cost>B)abort();
      bank.paid++;bank.closed+=owed;''')
 z=z.replace('   if(d+coin+pressure*old<=0)', '''   if(owed){
    if(d>-1e10&&(!(bank.mode&4096)||fraction<.9))rescue(bank.hurdle*(s.cost+m.dC-B)*INV_B);
    continue;
   }
   if(d+coin+pressure*old<=0)''')
 z=z.replace('purse.reset();closeWindows();','bank.show(iters,accepted);purse.reset();closeWindows();')
 assert z.count('bank.delta')==2 and 'bank.control' in z and '&& !over' not in z
 assert 'gain>0&&!over' in z and 'bank.begin(scale)' in z and 'bank.eligible+=owed' in z and 'if(owed){' in z
 return z
if __name__=='__main__':(b/'escrow.cpp').write_text(escrow(direct(linnet(),7)))
