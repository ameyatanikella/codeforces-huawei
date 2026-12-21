from pathlib import Path
import subprocess as sp,os,sys,csv,statistics as st,concurrent.futures as cf
b=Path(os.environ['BINDIR'])
tag,exe,sec,*opts=sys.argv[1:]
def task(j):
 p,o=j
 q=b/'baseline'/(p.stem+'_v27b.out')
 args=[b/exe,q,sec,*o.split(','),b/(tag+'_'+p.stem+'_'+o+'.out')]
 v=sp.check_output(args,stdin=p.open(),text=True).split()
 out=sp.check_output([b/'score',p,args[-1]],text=True);d=dict(l.split(': ',1)for l in out.splitlines()if ': 'in l)
 assert d['valid']=='yes'and abs(float(d['points'])-float(v[1]))<1.e-8 and abs(old[p.name]-float(v[0]))<1.e-8
 return [p.stem,o,float(v[1])-float(v[0]),*v]
old={x['file']:float(x['points'])for x in csv.DictReader(open('baseline.csv'))if x['arm']=='v27b'}
ps=sorted((b/'dev').glob('*.in'))
with cf.ThreadPoolExecutor(8)as pool,open(tag+'.csv','w')as f:
 w=csv.writer(f);w.writerow('case opt delta old new seconds calls checked rebuilt accepted'.split()+list(range(16)))
 for o in opts:
  z=list(pool.map(task,[(p,o)for p in ps]));w.writerows(z);f.flush()
  print(o,round(st.mean(x[2]for x in z)*25,6),sum(x[2]>1.e-10 for x in z),round(max(x[2]for x in z),6),round(st.mean(float(x[5])for x in z),4),[sum(int(x[i])for x in z)for i in range(6,21)],flush=True)
