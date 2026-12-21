"""Repeat all jobs active at the host clock discontinuities in
bondL. Keep every interrupted observation, including its route and log."""
import csv,os,sys,shutil,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
b=Path('bin/sparrow')
d=Path(__file__).parent
tag='bondL'
path=d/(tag+'.csv');raw=d/'bondL_interrupted.csv'
old=b/'bondL_interrupted';fresh=b/'bondL_retry'
if __name__=='__main__':
 if raw.exists() and path.read_bytes()!=raw.read_bytes():
  assert (d/'bondL_retries.tsv').exists()
  print('Timing group already completed.')
  sys.exit(0)
 rows=list(csv.reader(path.open()))
 assert len(rows)==2226
 ids=[i for i,r in enumerate(rows)if i and abs(float(r[3])-1.90)>.135]
 # Two observed whole seven-worker groups and any additional outliers.
 ids=sorted(set(ids).union(range(998,1005),range(1169,1176)))
 assert len(ids)<140
 assert [rows[i][1]for i in ids[:7]]==['bond:512','v38_original:r','plume_min','bond:384','bond:16','loon_min','v38_original']
 old.mkdir(exist_ok=True);fresh.mkdir(exist_ok=True)
 if not raw.exists():shutil.copy2(path,raw)
 for i in ids:
  case,arm=rows[i][:2]
  for p in (b/tag).glob(case+'_'+arm+'.*'):
   if not (old/p.name).exists():shutil.copy2(p,old/p.name)
 # Reuse the exact environment and scorer code from the original executor.
 assert [rows[i][1]for i in range(1169,1176)]==['bond:144','bond:3073','kiwi_min','bond:260','auk_min','grebe_min','teal_min']
 os.environ['SEED']='9482165'
 scope={'__file__':str(d/'bench.py')}
 sys.argv=['bench.py',fresh.name,'@'+str(b/'lagoon'),'1','1.9']
 exec((d/'bench.py').read_text().split('jobs=[(p,name)')[0],scope)
 jobs=[(b/'lagoon'/(rows[i][0]+'.in'),rows[i][1])for i in ids]
 with ThreadPoolExecutor(7)as group:repeated=list(group.map(scope['run'],jobs))
 logs=[]
 for i,r in zip(ids,repeated):
  assert r[:2]==rows[i][:2]and float(r[2])>0 and abs(float(r[3])-1.9)<.13,(i,r)
  logs.append([i+1,*rows[i][:2],rows[i][3],r[3],rows[i][2],r[2]])
  rows[i]=r
 with (d/'bondL_retries.tsv').open('w')as out:
  csv.writer(out,delimiter='\t').writerows([['line','case','arm','before_s','after_s','before_points','after_points'],*logs])
 for p in fresh.iterdir():shutil.copy2(p,b/tag/p.name)
 tmp=path.with_suffix('.resumed')
 with tmp.open('w')as out:csv.writer(out).writerows(rows)
 tmp.replace(path)
 print('restored',len(logs),'timed runs')
