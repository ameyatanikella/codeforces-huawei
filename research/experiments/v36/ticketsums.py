from pathlib import Path
import collections as co,sys,os
folder=Path(os.environ['D'])/sys.argv[1]
z=co.defaultdict(lambda:[0]*6)
for p in folder.glob('*_tickets.err'):
 if int(p.name.split('N')[-1].split('_')[0])<220:continue
 for l in p.read_text().splitlines():
  if l.startswith('TICKET '):
   t,c,i,*r=map(int,l.split()[1:])
   for j,x in enumerate(r):z[t,c,i][j]+=x
for t in range(4):
 print(t,"category fraction% then per 1000: chain, accepted, requested arc, live, changed and its share%")
 for c in range(4):
  rows=[z[t,c,i]for i in range(4 if c==3 else 7)]
  p=list(map(sum,zip(*rows)))
  for i,r in enumerate(rows):
   if not r[0]:continue
   print(str(c)+':'+str(i),round(100*r[0]/p[0],2),*[round(1000*x/r[0],2) for x in r[1:]],round(100*r[-1]/p[-1],1))
