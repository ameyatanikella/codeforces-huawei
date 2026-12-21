"""Evaluate predictive value of early edge reuse against a different run.
No submissions are ever read by this diagnostic."""
from pathlib import Path
import struct,sys,csv,collections,statistics as st,math
b=Path('bin/sparrow');d=Path(__file__).parent

def load(tag):
 for f in sorted((b/tag).glob('*_ember.samples')):
  x=f.read_bytes();n,t,k=struct.unpack_from('<3i',x)
  assert len(x)==12+56*k
  a=[[]for _ in range(n)]
  for u,v,first,last,total,peak,num,_,*q in struct.iter_unpack('<14i',x[12:]):
   if not num==sum(q):raise ValueError((u,v,num,q))
   a[u].append((v,[num,total,peak,total/num,last,first,q[-1],sum(q[3:]),sum(q[2:]),
       total**.5*num**.25*(sum(q[3:])+1)**.5,
       total**.5*(sum(q[3:])+1)**.5*math.exp(2*last/t),
       sum(r*w for r,w in zip(q,(.02,.06,.15,.40,.8,1.5))),
       total**.7*num**.2*math.exp(3*last/t),
       total**.4*num**.5*(sum(q[2:])+1)**.65*math.exp(2*last/t),
       total**.4*(q[5]+.5*q[4]+.25*q[3]+1)*math.exp(1.8*last/t)]))
  yield f.stem[:-6],a
def rank(tag,ref):
 from leader import by_panel
 top=by_panel([ref]);print("Comparison",top)
 table=collections.defaultdict(dict)
 for r in csv.DictReader((d/(ref+'.csv')).open()):
  if float(r['points'])>0 and (tag!=ref or r['name']!='ember'):table[r['case']][r['name']]=float(r['points'])
 names='visits time peak avg last first final suffix3 suffix4 combined recent growing resident episodes newest'.split()
 out=collections.defaultdict(lambda:[[0]*7 for _ in names]);seen=0
 def get(t,c,n):
  p=list(map(lambda x:int(x)-1,(b/t/(c+'_'+n+'.out')).read_text().split()))
  return {u:v for u,v in zip(p,p[1:])}
 for c,g in load(tag):
  options=table[c];best=max(options,key=options.get)
  routes=[(z,get(ref,c,z))for z in (top,best)]+[('self',get(tag,c,'ember'))]
  seen+=1
  for u,row in enumerate(g):
   for label,(_,s)in zip(['top','oracle','self'],routes):
    if u not in s:continue
    score=next((x for v,x in row if v==s[u]),None)
    for k in range(len(names)):
     y=out[label][k];y[0]+=1
     if score is None:continue
     h=sum(x[k]>score[k]for v,x in row)
     eq=sum(x[k]==score[k]for v,x in row)
     for j,n in enumerate((1,3,6,12,24,501)):y[j+1]+=min(1.,max(0.,(n-h)/eq))
 print(tag,seen,'cases')
 for label,lines in out.items():
  print(label,'        1     3     6    12    24   any')
  for nm,y in zip(names,lines):print('%-10s'%nm,*['%5.1f'%(100*t/y[0])for t in y[1:]])
if __name__=='__main__':rank(*sys.argv[1:])
