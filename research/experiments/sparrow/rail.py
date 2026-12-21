"""Offer the repair budget to roots likely to close or deliver a real
improvement. Train with counterfactual data from the opposite families.
The exact closure and the complete route must still pass all checks."""
from vireo import *
import statistics as st
def parameter(tag):
 f=d/('quill'+tag+'.dat')
 lines=f.read_text().splitlines();rows={};limits={}
 for l in lines:
  if l.startswith('fit '):
   i=int(l.split()[1]);r=[0.]*48
   for a,b0 in re.findall(r'(\d+)=([+\-0-9.e]+)',l):r[int(a)]=float(b0)
   rows[i]=r
  if l.startswith('eval '):limits[int(l.split()[1])]=float(l.split()[2])
 assert len(rows)==len(limits)==16
 return [rows[k]+[limits[k]]for k in range(16)]
def table():
 x=parameter('C');y=parameter('L')
 return [[(p+q)*.5 for p,q in zip(u,v)] for u,v in zip(x,y)]
def formula():
 return {0:'1.',1:'frac',2:'1./(invT*scal)',3:'min(1.,coin/scal)',4:'min(2.,q)',7:'h',8:'g',9:'min({d0,d1,d2})',12:'clamp(m.dC*price*INV_B/scal,-1.,1.)',14:'double(c-a)/N',16:'double(b-a==1||c-b==1)',37:'double(frac>=origin)',38:'clamp(q-bump/scal,-2.,2.)',40:'clamp(q+h,-.23,.23)',41:'clamp(h-.74,0.,1.)',42:'clamp(q-bump/scal+h,-.23,.23)',43:'clamp(q+.68*h,-.2,.2)',45:'clamp(q+h+g,-.4,.4)'}
def solver(z,arm=None,dummy=False):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 body=z.index('struct Filter{');a=z.index('  double key=',body);b0=z.index('  return accept;',a)
 orig=z[a:b0];basekey=orig.split('=',1)[1].split(';')[0]
 fields=formula()
 if dummy:
  rows=[[.01 if i in fields or i==48 else 0. for i in range(49)]for j in range(8)]
 else:rows=table()[:8]
 assert all(not w or j in fields or j==48 for r in rows for j,w in enumerate(r)),rows[0]
 if arm is None:
  decl='''  int tune=mode&7;
  const double*arr=parameters[tune];
  double fresh='''+'+'.join('arr[%s]*(%s)'%(j,t)for j,t in fields.items())+''';
  double old='''+basekey+''';
  double scale=mode&8?.45:mode&16?.75:1.;
  if(mode&32)scale=frac;
  if(mode&64)scale=1.-frac;
  if(mode&128)scale=frac>.41;
  if(mode&256)scale=frac<.80;
  double key=old+(fresh-arr[48]-.9926-old)*scale;
  if(mode&512)key=old;
  double rate=mode&1024?.36:mode&2048?.81:.56;
  double slope=mode&4096?.16:mode&8192?1.6:1.;
  if(mode&4194304)slope=-.91;
  if(mode&8388608)slope=0.;
  if(mode&16777216)rate*=frac<.25?1.88:.97;
  if(mode&33554432)rate*=frac<.21?2.2:frac<.5?1.48:.72;
  double step=mode&16384?.00062:mode&32768?.0071:.0022;
  if(mode&65536)key+=.48*(double(b-a==1||c-b==1)-.56);
  if(mode&131072)key-=.48*(double(b-a==1||c-b==1)-.56);
  if(mode&262144)key-=.54*clamp((m.dC*price*INV_B)/scal,-1.,1.);
  if(mode&524288)key+=.54*clamp((m.dC*price*INV_B)/scal,-1.,1.);
  if(mode&1048576)key-=(.99-.89*frac)*min(1.,coin/scal);
  if(mode&2097152)key-=(.21+.94*frac)*min(1.,coin/scal);
  bool accept=key>=boundary;
  boundary=clamp(boundary+step*(accept-rate*(.95+slope*(frac-.5))*paid),-8.,4.);
  trials++;picks+=accept;
'''
  z=z[:a]+decl+z[b0:]
  txt=',\n'.join('{'+','.join(format(t,'.8g')for t in q)+'}'for q in rows)
  sub('struct Filter{','struct Filter{\n int mode=0;long trials=0,picks=0;\n static constexpr double parameters[8][49]={'+txt+'};')
  sub(' const double curve=0.11,', ' filter0.mode=atoi(envs("MODE","0"));\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','fprintf(stderr,"rail %ld %ld %ld %ld %.4f\\n",iters,accepted,filter0.trials,filter0.picks,filter0.boundary);purse.reset();closeWindows();')
 else:
  vals=rows[arm&7]
  fresh='+'.join('(%s)*(%s)'%(format(vals[j],'.7g'),t)for j,t in fields.items()if vals[j])
  bias=vals[48]+.9926
  assert arm<8
  sub('  double key='+basekey+';','  double key='+fresh+'-('+format(bias,'.8g')+');')
 return z
if __name__=='__main__':
 if 'check'in sys.argv:
  assert 'arr[48]'in solver(vireo(),dummy=True)
  assert 'arr[48]'not in solver(vireo(),4,True)
  print('template checked')
 else:(b/'rail.cpp').write_text(solver(vireo()))
