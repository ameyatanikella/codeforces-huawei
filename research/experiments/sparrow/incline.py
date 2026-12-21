"""Rank admissible continuations using a model trained on other generated
routes. The one random Metropolis allowance and decisions at actual
closure are unchanged. The model affects only which branch to pursue."""
from aim import *
import re,statistics as st

def load(panel):
 rows={}
 for line in (d/('stairs'+panel+'.dat')).read_text().splitlines():
  if not line.startswith('fit '):continue
  k=int(line.split()[1]);t={int(i):float(x) for i,x in re.findall(r'(\d+)=([-+\d.]+)',line)}
  assert 4 in t and 5 in t
  rows[k]=[t.get(i,0.) for i in range(38)]
 assert len(rows)==16
 return rows

def table():
 a=load('B');b0=load('X')
 t=[[st.mean(pair) for pair in zip(a[k],b0[k])] for k in range(4,16)]
 return 'constexpr double slopes[12][38]={\n '+',\n '.join('{'+','.join('%.6g'%v for v in q)+'}' for q in t)+'\n};'

def prepare(z,table):
 z=z.replace('static bool retried;',table+'\n'+(d/'incline.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' incline.init();\n const double curve=0.11,')
 z=z.replace('fraction=frac;', 'fraction=frac;incline.phase=frac;')
 z=z.replace('  double ceiling=depth?pruneR*scal:0.;','''  double ceiling=depth?pruneR*scal:0.;
  bool rerank0=incline.enabled(depth);
  double bonusMax=rerank0?incline.cap*scal:0.;''')
 old='''    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});

    gain+=min(ceiling,weightR*opt);
    if(gain<=(branch?second:best))continue;
    int x=s.p[L],y=s.p[D-1];
    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;'''
 repl='''    double l0=weak(xi,yj),l1=weak(xj,yk),l2=weak(xk,yi);
    double opt=max({l0,l1,l2}),debt=gain;
    gain+=min(ceiling,weightR*opt);
    if(gain+bonusMax<=(branch?second:best))continue;
    int x=s.p[L],y=s.p[D-1];
    double taboo=tick-dead[x][y]<timeoutR?caution:0.;
    gain-=taboo*scal;
    if(rerank0){
     if(gain+bonusMax<=(branch?second:best))continue;
     gain=incline.eval(h,debt,gain,price,pressure*p,l0,l1,l2,taboo,t<0,i==g,(l0==opt?(xi==N||yj==N):l1==opt?(xj==N||yk==N):(xk==N||yi==N)));
    }'''
 assert z.count(old)==1
 z=z.replace(old,repl).replace('    bound=max(bound,(branch?second:best)-ceiling);','    bound=max(bound,(branch?second:best)-ceiling-bonusMax);')
 z=z.replace('purse.reset();closeWindows();','incline.show(iters,accepted);purse.reset();closeWindows();')
 assert z.count('incline.phase=frac')==1 and z.count('ceiling-bonusMax')==1
 return z
if __name__=='__main__':
 if 'test' in sys.argv:
  z=prepare(direct(linnet(),7),'constexpr double slopes[12][38]={};')
  print('incline template',len(z))
 else:(b/'incline.cpp').write_text(prepare(direct(linnet(),7),table()))
