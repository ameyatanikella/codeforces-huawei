import csv,sys,statistics as st,math,glob
from pathlib import Path
from collections import defaultdict
def route_selection(p):
 with p.open()as f:
  n=int(f.readline().split()[0])
  for _ in range(n*3):f.readline()
  m=int(f.readline())
  for _ in range(m):f.readline()
  span=sum(int(b)-int(a)+1 for (a,b) in (f.readline().split()for _ in range(n)))
  return 'altitude' if span>n*160 else 'updraft'
for tag,data in [('ascent100','s1217a'),('aloft100','contrast100')]:
 if tag not in sys.argv[1:]:continue
 z=defaultdict(dict)
 for r in csv.DictReader(open('bin/cf_local/runs/'+tag+'/scores.csv')):
  z[r['file']][r['arm']]=float(r['points'])
 assert len(z)==100
 a=[]
 for f,r in z.items():
  k=route_selection(Path('bin/cf_local/cases',data,f+'.in'))
  t=r[k]; a.append((k,t,t-.5*(r['v38_original']+r['repeat38']),t-r['v39b']))
 print(tag,'fast cool count',sum(x[0]=='updraft'for x in a),'per 25',25*st.mean(x[1]for x in a))
 for i in [2,3]:
  print('v38' if i==2 else 'v39b',round(st.mean(x[i]for x in a)*25,4),'SE',round(st.stdev(x[i]for x in a)*2.5,4))
