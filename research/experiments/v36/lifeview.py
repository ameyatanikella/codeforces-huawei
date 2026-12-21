from pathlib import Path
import sys,os,collections as co
folder=Path(os.environ['D'])/sys.argv[1]
z=co.defaultdict(lambda:[0]*6)
for p in folder.glob('*_life.err'):
 if int(p.name.split('N')[-1].split('_')[0])<220:continue
 for l in p.read_text().splitlines():
  if l.startswith('OBS '):
   t,c,i,*r=map(int,l.split()[1:])
   for j,x in enumerate(r):z[t,c,i][j]+=x
for t in range(4):
 print(t,"cat:choice, fraction, chain, accept, retain, alive, new (/1000), new %")
 for (u,c,i),r in sorted(z.items()):
  if t!=u:continue
  p=z[u,0,0]
  if r[0]/p[0]<.003:continue
  print(str(c)+':'+str(i),int(r[0]/p[0]*1000),*[round(1000*x/r[0],2) for x in r[1:]],round(100*r[-1]/p[-1],1))
