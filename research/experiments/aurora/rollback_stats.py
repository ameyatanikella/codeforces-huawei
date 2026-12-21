import csv,sys
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent
rec=list(csv.DictReader((d/'inspecttip.csv').open()))
assert len(rec)==200
seen=set()
with (d/'rollbacks.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('case seed attempts accepted undo_checks success_checks'.split())
 vals=[]
 for r in rec:
  case,i,k=r['case'],r['seed'],r['arm']
  assert (case,i)not in seen
  seen.add((case,i))
  assert int(r['budget'])>=int(r['cost'])>=0
  log=Path('bin/stride/inspecttip')/(case+'_'+i+'_'+k+'.log')
  a,b=map(int,log.read_text().split())
  v=[a,b,a//128,b//128];w.writerow([case,i,*v]);vals.append(v)
 print('Retry totals',[sum(k)for k in zip(*vals)])
