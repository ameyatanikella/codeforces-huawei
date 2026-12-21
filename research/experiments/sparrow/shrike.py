from kestrel import *
from gate import fitdata
def efficient(z,target='.56',idx=12):
 a,b0=fitdata('fitB');c,d0=fitdata('fitX')
 w=[str(round((u+v)/2,4)) for u,v in zip(a[idx],c[idx])]
 v=str(round((b0[idx][2]+d0[idx][2])/2,4))
 assert [i for i,x in enumerate(w)if float(x)]==[0,1,2,3,4,7,8,12,37]
 code='''// Learned on randomized legal and constrained instances. Rank repairs
// compactly, then adjust the cutoff to track a fraction of the opportunities
// offered by the standard screening rule. The search still uses the true bill.
struct Filter{
 double boundary=@v;
 bool select(const State&s,const Move&m,double raw,double coin,double frac,double invT,double price,double bump,bool paid){
  if(raw+coin<bump-1.78*scal)return false;
  auto loss=[&](int i,int j){
   if(i<0||j==N)return 0.;
   int x=s.p[i],y=s.p[j];unsigned q=junction[x][y];
   return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  int a=m.a,b=m.b,c=m.c+1;
  double d0=loss(a-1,b),d1=loss(b-1,c),d2=loss(c-1,a);
  double h=max({d0,d1,d2}),g=d0+d1+d2-h-min({d0,d1,d2});
  double q=(raw+coin)/scal;
  double key=@0+frac*(@1)+(@2)/(invT*scal)+@3*min(1.,coin/scal)+@4*min(2.,q)+@7*h+(@8)*g+@12*clamp(m.dC*price*INV_B/scal,-1.,1.)+@37*(frac>=origin);
  bool accept=key>=boundary;
  boundary=clamp(boundary+.0022*(accept-(@t)*paid),-6.,2.);
  return accept;
 }
} filter0;
'''
 code=re.sub(r'@(\d+)',lambda m:w[int(m[1])],code.replace('@v',v).replace('@t',target))
 z=z.replace('static void anneal(',code+'\nstatic void anneal(')
 z=z.replace('     if(d+grant+radiusW*scal<=bump)return;', '     if(d+grant+radiusW*scal<=bump&&d+coin+1.78*scal<=bump)return;')
 z=z.replace('    if(d+grant>bump&&precedenceBlock(s,m)){', '''    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)&&precedenceBlock(s,m)){''')
 assert 'filter0.select' in z
 return z
def shrike():return efficient(talon(swift(rook())))
if __name__=='__main__':ship('shrike',shrike(),415)
