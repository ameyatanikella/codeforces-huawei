from pathlib import Path
import os,csv,collections as co,subprocess,concurrent.futures as cf,sys
root=Path(os.environ['D']);p=Path('../research_v20/bench_shadow_holdout')
d=co.defaultdict(list)
for group in ['checkpoint','longshh']:
 for r in csv.DictReader(open(group+'.csv')):
  if r['arm'].startswith('v27b') and r['valid']=='1':d[r['file']].append((float(r['points']),group,r['arm']))
def one(k):
 base,group,a=max(d[k]);pin=p/(k+'.in')
 order=root/group/(k+'_'+a+'.out')
 to=root/'calm';to.mkdir(exist_ok=True)
 score=base;data=[]
 for i,pr in enumerate(sys.argv[2:]):
  name,*args=pr.split(':')
  out=to/(k+'_'+str(i)+'.out')
  r=subprocess.run([root/name,order],stdin=pin.open('rb'),text=True,capture_output=True,check=True,env=dict(os.environ,SAVE=str(out),ROUTE_TL=sys.argv[1],**dict(q.split('=')for q in args)))
  v=float(subprocess.check_output([root/'score',pin,out],text=True).split()[-1])
  u=list(map(float,r.stdout.split()))
  assert abs(v-u[-2])<1e-8 and abs(score-u[-3])<1e-8
  data.extend([pr,v-score,int(u[4]),v])
  score=v;order=out
 return [k,group,a,base,*data]
with cf.ThreadPoolExecutor(6)as t,open('calm.csv','w')as f:
 w=csv.writer(f);rows=[]
 for row in t.map(one,d):
  w.writerow(row);f.flush();rows.append(row)
print(len(rows),'seed, stages',*[round(sum(z),6)for z in list(zip(*rows))[3::4]])
