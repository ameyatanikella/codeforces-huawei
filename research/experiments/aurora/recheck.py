import subprocess,os,concurrent.futures as fu,csv
from pathlib import Path
d=Path('bin/stride')
rows=[r for r in csv.DictReader(Path(__file__).with_name('test50.csv').open())if r['arm']=='summit']
def test(r):
 u=r['case'];seed=r['seed'];v=d/'test50'/f'{u}_{seed}_summit.out'
 with (d/'dev50'/(u+'.in')).open()as f:
  c,z,t=subprocess.check_output([d/'same'],stdin=f,env=dict(os.environ,ORDER=str(v),ROUTE_RNG=seed),text=True).split()
 return [u,seed,int(c),float(z)*float(r['points']),float(t)]
with fu.ThreadPoolExecutor(8)as pool:
 a=list(pool.map(test,rows))
with Path(__file__).with_name('windows.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('id seed verified delta duration'.split());w.writerows(a)
print('checked',sum(v[2]for v in a),'wins',sum(v[3]>1e-10 for v in a),'delta25',sum(v[3]for v in a)*25/len(a),'max time',max(v[4]for v in a))
