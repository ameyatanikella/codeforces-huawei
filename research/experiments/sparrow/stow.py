"""Insert a backwards displacement DP into the walk or final search.
Each tested permutation and every incumbent retains its true score."""
from loon import *
from build import probe
def buffer(z,fixed=None):
 live=fixed is None
 def put(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,t)
 q=(d/'stow.inc').read_text()
 if not live:
  assert fixed<8192
  q=q.replace(' int mode=0,step=0;',f' static constexpr int mode={fixed};int step=0;')
  q=q[:q.index(' long calls=')]+q[q.index(' void scan('):]
  q=q[:q.index('  if(mode&65536){')]+q[q.index('  if(cand.cost>B'):]
  q=q[:q.index('  ++improved;')]+q[q.index('  offerBest(cand);'):]
  for line in ['     ++cells;','  ++done;','  double t=elapsed();','   calls++;total+=N;','  spent+=elapsed()-t;']:q=q.replace(line,'')
  q=q.replace('if(!validOrder(out))abort();','if(!validOrder(out))return;')
 put('static void anneal(',q+'\nstatic void anneal(')
 if live:
  put(' propagateWindows();',' propagateWindows();stow.start();')
  put(' fputs(buf.c_str(),stdout);',' stow.show();fputs(buf.c_str(),stdout);')
 if live or fixed&128:
  hook='    net.solve(b,deadline,max(0,net.n-960));'
  put(hook,hook+'''
    if(stow.mode&128)stow.apply(min(deadline,elapsed()+.017),stow.mode&256?2:1);''')
 if live or not(fixed&512):
  hook='    static Band w;'
  put(hook,'''    if(!(stow.mode&512)){
     stow.apply(min(TL*.979,elapsed()+TL*(stow.mode&1024?.045:.016)),stow.mode&2048?2:48);
     cur=BEST;
    }
'''+hook)
 if live or fixed&4096:
  hook='  State s=BEST.p.empty()?cur:BEST;'
  put(hook,'  if(stow.mode&4096)stow.apply(TL*.989,2);\n'+hook)
 return z
if __name__=='__main__':
 for m in [None,0,1,128,129,512+128,1024,2048,4096]:
  z=buffer(dunlin(),m)
  assert z.count('{')==z.count('}')and (m==None or 'stow.show' not in z)
  print('stow',m,len(z))
  if m is None and 'inspect'not in os.environ:
   (b/'stow.cpp').write_text(z)
   hook='stow.apply(elapsed()+TL,1000);stow.show();'
   zz=probe(z,'',hook)
   assert hook in zz
   (b/'stowTest.cpp').write_text(zz)
