from pathlib import Path
import csv,sys,os,collections as co,subprocess,statistics as st,concurrent.futures as cf
d=Path(os.environ['D']);src=d/'snapshots';g,sec,*arms=sys.argv[1:]
to=d/g;to.mkdir(exist_ok=True)
truth={r['file']:float(r['points']) for r in csv.DictReader(open('snapshots.csv')) if r['arm'].startswith('snaps:')and int(r['file'].split('_N')[1])>=180}
def one(t):
 k,arm=t;inp=d/k.split('_')[0]/(k+'.in')
 name,*v=arm.split(':')
 snap=src/(k+'_snaps:ROUTE_RNG=51429.err')
 x=subprocess.run([d/name,snap],stdin=inp.open('rb'),text=True,capture_output=True,check=True,env=dict(os.environ,ROUTE_TL=sec,**dict(a.split('=')for a in v)))
 rows=[]
 for line in x.stdout.splitlines():
  terms=line.split()
  i,pen,z,best,end,first,n,t=map(float,terms[:8])
  if end:
   fn=to/(k+'_'+arm+'_'+str(int(i))+'.out');fn.write_text(' '.join(terms[8:])+'\n')
   pts=float(subprocess.check_output([d/'score',inp,fn],text=True).split()[-1])
   assert abs(pts-end)<1.e-7
  rows.append((arm,k,int(i),int(pen),truth[k],z,best,end,first,n,t))
 return rows
if __name__=='__main__':
 with cf.ThreadPoolExecutor(6)as w,open(g+'.csv','w')as f:
  o=csv.writer(f);o.writerow('arm key phase pen full raw simple beam first n time'.split())
  for rows in w.map(one,[(k,a)for k in sorted(truth)for a in arms]):o.writerows(rows);f.flush()
