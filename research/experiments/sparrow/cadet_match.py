"""Compare throughput at fixed data, as a single job and at 7 workers."""
import subprocess as sp,os,csv,re,concurrent.futures as cf,statistics as st,time
from pathlib import Path
d=Path(__file__).parent;b=Path('bin/sparrow')
def run(t):
 i,job,tl=t
 tic=time.monotonic()
 out=sp.check_output([b/'cadet_cf'],env=dict(os.environ,ROUTE_TL=str(tl)),text=True,input=str(job),timeout=10)
 dt=time.monotonic()-tic
 row=out.split()
 assert row[:2]==['cadet',str(job)]and row[-2:]==['valid','1'],row
 assert abs(float(row[4])-[52.2020,32.33701,25.79238][job])<.0001
 return i,job,tl,round(dt,4),*row[3:5],*row[6:14:2]
if __name__=='__main__':
 import sys
 tag=sys.argv[1]
 tl=float(sys.argv[2])if len(sys.argv)>2 else 2.19
 names='block family tl wall init initial steps accepted end final'.split()
 with (d/(tag+'.csv')).open('x')as out:
  w=csv.writer(out);w.writerow(names)
  for r in [0,1,2]:
   z=run((0,r,tl));w.writerow(z);print(z,flush=True)
  with cf.ThreadPoolExecutor(7)as pool:
   for i in range(1,4):
    for z in pool.map(run,[(i,(k+i)%3,tl)for k in range(7)]):w.writerow(z)
  out.flush()
  rows=list(csv.DictReader((d/(tag+'.csv')).open()))
  for i in [0,1,2]:
   x=[int(r['steps'])for r in rows if int(r['family'])==i and r['block']!='0']
   print(tag,i,'range',min(x),st.median(x),max(x),flush=True)
