import sys,os,subprocess,csv,statistics as st,concurrent.futures as cf
from pathlib import Path
from diversity import summarize
root=Path(os.environ['D'])
name,arm,group=sys.argv[1:4]
params=dict(e.split('=')for e in sys.argv[4:])
d=root/name;d.mkdir(exist_ok=True)
def run(item):
 k,rows=item
 a=sorted((root/group).glob(k+'_v27b*.out'))
 b=root/'study0'/(k+'.in');o=d/(k+'.out')
 r=subprocess.run([root/arm]+a,stdin=b.open('rb'),capture_output=True,text=True,check=True,env=dict(os.environ,**params,SAVE=str(o)))
 t=subprocess.check_output([root/'score',b,o],text=True)
 z=[list(map(float,f.split()))for f in r.stdout.splitlines()]
 best=max(x[0] for x in rows);val=float(t.split()[-1]);assert abs(val-z[-1][4])<1.e-8
 return [k,best,val,val-best,st.mean(r[3]-r[2]for r in z),max(r[3]-r[2]for r in z),sum(r[3]>r[2] for r in z),sum(r[6]for r in z),sum(r[7]for r in z),max(r[8]for r in z),sum(r[9]for r in z),sum(r[10]for r in z)]
with cf.ThreadPoolExecutor(6)as pool,open(name+'.csv','w')as f:
 w=csv.writer(f);w.writerow('file best result net meanLift maxLift improvements visits labels widest pruned time'.split())
 rows=list(pool.map(run,summarize(group).items()));w.writerows(rows)
print(name,len(rows),'best result net avg max wins visits labels maxwidth pruned time',*[round(sum(c) if i!=8 else max(c),5)for i,c in enumerate(zip(*(r[1:]for r in rows)))])
