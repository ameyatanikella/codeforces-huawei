"""Vary the tradeoff during intermediate moves. Every incumbent is
still measured and checked against the original three terms."""
from kagu import *
def vary(z,mode=None):
 live=mode is None
 def sub(a,t,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,t)
 src=(d/'pendulum.inc').read_text()
 if live:
  src=src.replace(' int mode=0;',' int mode=0;ll count=0,verified=0;double sum=0,xb=0,xr=0,db=0,dr=0;')
  src=src.replace('  CHECK','''  if(norm<0||!isfinite(norm)||bill<.5||bill>2.||risk<.99e-6||risk>4e-6)abort();
  if((mode&7)==0&&(risk!=2.e-6||bill!=1.))abort();
  count++;sum+=norm;
  xb+=bill-1.;xr+=risk*500000.-1.;
  db+=fabs(bill-1.);dr+=fabs(risk*500000.-1.);''')
  sub(' propagateWindows();',' propagateWindows();pn.mode=atoi(envs("MODE","0"));')
 else:src=src.replace(' int mode=0;',f' static constexpr int mode={mode};').replace('  CHECK','')
 sub('static inline double deltaF(',src+'\nstatic inline double deltaF(')
 for x in ['(double)m.dEi*2e-6','dr*2e-6','de*2e-6','int(z>>17)*2.e-6','m.dEi*2.e-6']:
  sub(x,x.split('*')[0]+'*pn.risk')
 sub('- .000002*h.dEi'.replace(' ',''),'-pn.risk*h.dEi')
 sub('-r*.000002','-r*pn.risk',2)
 sub('  limit=.70*unit;','  limit=.70*unit;')
 if live or mode&512:
  sub('return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;', 'return res[u]+bid[v]-(e&524287)*slope+(e>>19)*((pn.mode&512)?pn.risk:.000002);')
 sub('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','''    if(mainPass){
     if(soft&&!(iters&4095))pn.update(s,frac);
     price=(1.0+initprice*extra*max(0.0,1.0-frac/pEnd))*pn.bill;
    }''')
 sub('BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B','BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B+(pn.risk-2.e-6)*(BEST.Ei-s.Ei)')
 sub('purse.reset();closeWindows();','pn.stop();purse.reset();closeWindows();')
 if live:
  sub('  double d=deltaF(s,m,1,price);\n  if(soft){','''  double d=deltaF(s,m,1,price);
  if((pn.mode&32768)&&!(iters&255)&&isfinite(d)){
   double exact=logq((s.Gi+m.dGi)*.001)-logq(s.G)-price*m.dC*INV_B-pn.risk*m.dEi;
   if(fabs(d-exact)>9.e-7||s.cost+m.dC>B)abort();
   pn.verified++;
  }
  if(soft){''')
  sub('pn.stop();purse.reset();closeWindows();','''pn.stop();purse.reset();closeWindows();
 if((pn.mode&32768)&&!BEST.p.empty()&&(abs(scoreF(BEST.p)-BEST_F)>1.e-7||!validOrder(BEST.p)||BEST.cost>B))abort();
 fprintf(stderr,"pendulum %ld %ld %lld %lld %.12g %.12g %.12g %.12g %.12g\\n",iters,accepted,pn.count,pn.verified,pn.sum,pn.xb,pn.xr,pn.db,pn.dr);''')
 return z
if __name__=='__main__':
 z=vary(kagu());print('pendulum',len(z))
 if 'inspect'not in os.environ:(b/'pendulum.cpp').write_text(z)
