"""Screen intermediate counters on one set and compare performance
on an independent set. Treat implementation arms as related."""
from predict import *
b=Path('bin/sparrow')
def loadtags(tags):
 tb=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   k,c=r['name'],r['case']
   if not k.startswith('barrier:')or k=='barrier:8192':continue
   a=next(l for l in (b/t/(c+'_'+k+'.log')).read_text().splitlines()if l.startswith('barrier '))
   m,it,asked,opened,tested,legal,direct,deep,landed,high,audits=map(int,a.split()[1:])
   tb[m].append((float(r['points'])*25,it,asked,opened,direct+landed,high))
 assert len(tb)==16 and all(len(l)==50 for l in tb.values())
 features=[]
 for m in sorted(tb):
  score,it,asked,opened,won,high=map(sum,zip(*tb[m]))
  features.append([score/50,high/50,won/it,won/asked,won/opened,high/max(1,won),it/50,won/50])
 return list(zip(*features))
def show():
 a=loadtags(['barrierW','barrierA']);b=loadtags(['barrierV','barrierI'])
 print('16 active modes     r local   r next   rank next  pairs  r self  reversed')
 for name,x,y in zip(['score','records','wins/proposal','wins/request','wins/opening','records/win','proposals','wins'],a,b):
  w,n=concord(x,b[0])
  print('%-17s  %+.3f  %+.3f   %+.3f     %3d/%3d  %+.3f   %+.3f'%(name,corr(x,a[0]),corr(x,b[0]),corr(ranks(x),ranks(b[0])),w,n,corr(x,y),corr(y,a[0])))
if __name__=='__main__':show()
