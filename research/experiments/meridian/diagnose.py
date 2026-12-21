"""Check how the upper screen influences actual available chain choices."""
from build import *
from north import proof,corrected,source
def diagnose(z):
 z=replace(z,'static int retried;', '''struct ScreenCount{
  long long all,probable,none,skip,early,late,live;
  double slopeWorst,errMean;
 } gate0[12];
static int epoch0;
static int retried;''')
 z=replace(z,'fraction=frac;', 'fraction=frac;epoch0=min(10,int(frac*10));')
 z=replace(z,'    if(rem+pressure*d+0.005*scal<=bound)continue;', '''    ScreenCount &o=gate0[epoch0];o.all++;
    if(FV_invQG==0)o.none++;
    double eps=.005*scal;
    double adaptive=3.e-8+300.*fabs(s.invQG-FV_invQG);
    if(rem+pressure*d+eps<=bound)o.skip++;
    if(rem+pressure*d+adaptive<=bound)o.early++;
    if(rem+pressure*d+eps<=bound&&rem+pressure*d+adaptive>bound){
     o.probable++;
     Move test=h;deltaBlock(s,test);double fee=relief.add(s,test);
     double exact=room+deltaF(s,test,1,price)+fee;
     if(exact+pressure*d>bound){
      o.late++;auto never=[](int){return false;};
      int pay=w.delta(s,test,d,never);
      if(pay!=w.forbidden&&exact-pressure*pay>bound&&precedenceBlock(s,test))o.live++;
     }
    }
    if(rem+pressure*d+eps<=bound)continue;''')
 z=replace(z,'purse.reset();closeWindows();',r'''purse.reset();closeWindows();
 for(int i=0;i<10;i++){
  auto q=gate0[i];
  fprintf(stderr,"%d %lld %lld %lld %lld %lld %lld %lld\n",i,q.all,q.probable,q.none,q.skip,q.early,q.late,q.live);
 }''')
 return z
if __name__=='__main__':
 from cpu import cpu
 z=cpu(diagnose(corrected(source())))
 if len(sys.argv)==1:print(len(z))
 else:compile_one('gateCount',z)
