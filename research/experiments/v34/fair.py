"""Retain first attempts. Re-run a full input across all arms if the machine suspended.
Never select runs by points. Never replace a bad exit, invalid result or timeout."""
import os,csv,sys,subprocess as sp,shutil
from pathlib import Path
b=Path(os.environ['BINDIR']);tag,split,tl=sys.argv[1:4]
src=Path(tag+'.csv')
def read(p):return list(csv.DictReader(open(p)))
rows=read(src);arms=sorted(set(x['arm']for x in rows))
def issue(r):
 if float(r['wall'])>5 or r['valid']!='1':return False
 hard=4.75 if tl=='default' else float(tl)
 return float(r['cpu'])<.72*hard and float(r['cpu'])<.77*float(r['wall'])
bad=sorted({x['file'] for x in rows if issue(x)})
if bad:
 print('entire matched blocks for host interruption',bad,flush=True)
 folder=b/(tag+'_interrupted');folder.mkdir(exist_ok=True)
 for p in bad:(folder/p).write_bytes((b/split/p).read_bytes())
 out=tag+'_retry'
 sp.run(['python3','run.py',out,folder.name,tl,','.join(arms)],check=True)
 z=read(out+'.csv')
 assert len(z)==len(arms)*len(bad) and all(not issue(r)for r in z)
 assert all(r['valid']=='1' for r in rows if r['file']in bad)
 assert {r['binary'] for r in z}=={r['binary']for r in rows}
 rows=[x for x in rows if x['file']not in bad]+z
with open(tag+'_fair.csv','w')as f:
 w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
