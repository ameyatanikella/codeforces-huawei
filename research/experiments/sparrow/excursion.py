from progress_build import *
def trace(z):
 def put(a,c):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,a+c)
 put('} labProgress;', '\n'+(d/'excursion.inc').read_text())
 put('labProgress.take(s,iters,accepted,changes,win.total,1./(invT*scale),frac);',
     ' excursion.take(s,frac,win.total,soft?pressure:0.,1./(invT*scale));')
 put('labProgress.end();','excursion.show();')
 return z
if __name__=='__main__':
 for k in sources(81):trace(tagged(k))
 print('81 instrumentable')
