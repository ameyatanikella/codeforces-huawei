"""Compile fixed policies for the third-cut experiment and compare them
on four independent panels against pairs of both primary controls."""
from workshop import *
from glacier import adapt
from glacier_check import report
import json
def choice(key):
 return json.loads((d/(key+'_choices.json')).read_text())
def build(key,pairs):
 sol={p.split('=')[0]:int(p.split('=')[1]) for p in pairs}
 for n,i in sol.items():
  assert n.isalnum()and 0<i<1024
  assert not (d/(n+'.py')).exists() and not (b/(n+'.cpp')).exists()and not Path('versions/compact',n+'.cpp').exists()
 batch={n:adapt(dunlin(),i)for n,i in sol.items()}
 with (d/(key+'_choices.json')).open('x')as out:out.write(json.dumps(sol)+'\n')
 release(batch)
def study(key,start,end):
 batch=choice(key)
 arms=[n+'_min'for n in batch]+['glacier:'+str(m)for m in [0,16,20,53]]+['nene_min','kea_min','puffbird_min']
 sp.check_call([sys.executable,d/'rove_cases.py'])
 from matchclock import choose
 tl=choose(key+'Clock'+str(start))
 print('Calibrated budget',tl,flush=True)
 tags=[]
 for i,group in enumerate(['gully','lowland','thicket','pampas']):
  tag=key+str(i);tags.append(tag)
  if i not in range(start,end):continue
  trial(tag,group,2,arms,tl,[3741987,1499907,6550103,8446342][i])
  summary(tags)
  report(tags)
if __name__=='__main__':
 key=sys.argv[1]
 if sys.argv[2]=='build':build(key,sys.argv[3:])
 else:study(key,*map(int,sys.argv[2:]))
