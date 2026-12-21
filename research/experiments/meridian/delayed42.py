"""Track short-term room measured against accepted incumbents under current prices."""
from axis import axis
from beacon import route
from build import *
from crossing import audit
from cpu import cpu
def delayed(z,m=None):
 decl='static int delayMode;' if m is None else f'static constexpr int delayMode={m};'
 z=replace(z,'struct Filter{',decl+'''
struct Clearance{
 struct Record{
  double quality,bill,late;
  double mark(double p,double w)const{return quality-bill*p-late*w;}
 } hist[256];
 int cursor=0,n=0;long seen=-1;
 double room=0;
 void update(const State&s,long hits,int debt,double p,double cost,double invT){
  if(hits==seen)return;
  seen=hits;
  Record now{logq(s.G)-.002*s.E,s.cost*INV_B,double(debt)};
  int length=delayMode&1?8:delayMode&2?128:32;
  double y=now.mark(p,cost);
  if(n>=length){
   double delta=y-hist[cursor].mark(p,cost);
   if(delayMode&4)delta=y-max(hist[cursor].mark(p,cost),hist[(cursor+length/2)%length].mark(p,cost));
   if(delayMode&8){
    double inc=y-hist[(cursor+length-1)%length].mark(p,cost);
    room=clamp(.87*room+inc,-1.5/invT,3./invT);
   }else room=clamp(delta,-2./invT,3./invT);
  }
  hist[cursor]=now;
  if(++cursor==length)cursor=0;
  if(n<length)++n;
 }
 double draw(double coin,double invT)const{
  double t=delayMode&16?.52:delayMode&32?.13:.28;
  double change=(delayMode&64)?-room:room;
  double v=max(0.,change+(delayMode&128?.36:.74)/invT);
  if(delayMode&256)return coin*clamp(1.+t*change*invT,.40,1.85);
  return (1.-t)*coin+t*v;
 }
};
struct Filter{''')
 if m is None:z=replace(z,' propagateWindows();',' delayMode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,' double reflect=.385;', ' Clearance running;\n double reflect=.385;')
 z=replace(z,'   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '''   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;
   if(fraction>(delayMode&512?.54:.16)&&fraction<.962){
    running.update(s,accepted,win.total,price,pressure,invT);
    if(!(delayMode&1024)||carry<0)coin=running.draw(coin,invT);
   }''')
 return z
if __name__=='__main__':
 a=delayed(route())
 b=delayed(axis(route(),4))
 c=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_delay':cpu(a),'cpu_delayA':cpu(b),'delayAud':c})
