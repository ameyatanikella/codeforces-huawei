from poolread import *
from audit import harness
def generate():
 z=base()
 c=z[z.index('static vector<vector<int>>preferred;'):z.index('struct LinkHistory{')]
 return harness(c+source('calendar')+source('calendarbench'),'collectData()')
def collect():
 n='lkcalendarbench';write(n,generate())
 if not (g/n).exists():cc(n)
 verify()
 out=j/'schedules'
 out.mkdir(exist_ok=True)
 for train in [True,False]:
  def one(x):
   row,tag,names=x
   where=out/(tag+'_'+row['id']+'.dat')
   env=dict(os.environ,FEATURE_PATH=str(where))
   if train:env['SLIM']='yes'
   run=sp.run([g/n],env=env,input=pack(x),capture_output=True,check=True)
   count,marks,elapsed=run.stdout.decode().split()
   assert where.stat().st_size==int(count)*112
   return where.name,row['n'],int(count),int(marks),float(elapsed)
  with ThreadPoolExecutor(6)as pool:rows=list(pool.map(one,pools(train)))
  path=out/('train.csv' if train else 'test.csv')
  with path.open('w') as fh:
   w=csv.writer(fh);w.writerow('file nodes examples positive time'.split());w.writerows(rows)
  print('train' if train else 'test',len(rows),sum(x[2]for x in rows),sum(x[3]for x in rows),'mean ms',1000*st.mean(x[-1] for x in rows))
if __name__=='__main__':
 from sequential import run
 collect()
 run('calendarfit')
