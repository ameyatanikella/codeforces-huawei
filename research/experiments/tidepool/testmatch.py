from pathlib import Path
import subprocess,os,csv,concurrent.futures as fut,statistics as st
d=Path(__file__).parent;b=Path('bin/stride')
from four import seeds
inputs=[r for r in csv.DictReader((d/'distinct.csv').open()) if r['arm']=='eddy']
dest=b/'assignment_probe'
dest.mkdir(exist_ok=True)
(dest/'cmd.txt').write_text('matchprobe assignment_probe lagoon50 0.036')
def run(r):
 f,i=r['case'],r['seed']
 src=b/'lagoon50'/(f+'.in');before=b/'distinct'/(f+'_'+i+'_eddy.out')
 v0=float(r['points'])
 for k in ['single','blocks']:
  out=dest/(f+'_'+i+'_'+k+'.out')
  env=dict(os.environ,ROUTE_RNG=i,ROUTE_TL='0.036',ROUTE_START=str(before))
  if k=='blocks':env['ROUTE_BLOCKS']='1'
  with src.open()as x,out.open('w')as y:q=subprocess.run([b/'matchprobe-cpu'],stdin=x,stdout=y,stderr=subprocess.PIPE,text=True,env=env,check=True)
  ans=subprocess.check_output([b/'score',src,out],text=True).splitlines()
  assert ans[0]=='valid: yes' and float(ans[-1].split()[-1])+1e-8>=v0
  yield [f,i,k,v0,float(ans[-1].split()[-1]),*map(int,q.stderr.split())]
with fut.ThreadPoolExecutor(8)as pool:table=sum(pool.map(lambda r:list(run(r)),inputs),[])
with(d/'assignments.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('case seed kernel before after trials changes accepted'.split());w.writerows(table)
for a in ['single','blocks']:
 r=[j for j in table if j[2]==a]
 delta=[25*st.mean(q[4]-q[3]for q in r if int(q[1])==s)for s in seeds]
 print(a,len(r),'totals',*[sum(row)for row in list(zip(*r))[5:]],'delta',st.mean(delta),delta)
