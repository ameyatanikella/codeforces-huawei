import sys,csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
panel=[]
for p in Path('bin/stride/loadmeter').glob('*.log'):
 q=p.read_text().splitlines()
 if len(q)!=11:continue
 dt,unit=map(float,q[-1].split());case=p.stem[:3]
 for name,line in zip('bath braid fan quick old cBath cBraid cFan cQuick cOld'.split(),q):
  n,y,c,t=map(int,line.split())
  panel.append([case,name,n,y,c,t/unit,dt])
with(d/'stage.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('group method trials accepts samples duration total'.split());w.writerows(panel)
for name in sorted({q[1]for q in panel}):
 r=[q[2:]for q in panel if q[1]==name]
 n,y,c,t,dt=map(sum,zip(*r))
 if c:print('%8s %7.1f M %7.3f%% success %8.1f ns %5.1f%% of walk'%(name,n/1e6,100*y/n,1e9*t/c,100*n*t/c/dt))
