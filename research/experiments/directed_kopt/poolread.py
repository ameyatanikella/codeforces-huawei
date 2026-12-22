"""Training and test inputs for adjacencies, all generated locally.

The record labels are frequencies across entire solver outputs. Do not
supply any solutions to the predictor at deployment. Whole generator seeds
are assigned to a single split, including all variants and siblings.
"""
from common import *
TRAIN=['lkcascade_a','lktariff_a','lktutor_a','lkonce_a','lkports_a','lkbelief_a','lkbeyond_a','lkdouble_a','lksplit_a','lkmarch_a_clock']
EVAL=['lkmatched_21','lkmatched_22','lkgather_a','lkconveyor_a']
def pools(train):
 used=set()
 for tag in TRAIN if train else EVAL:
  meta=json.load((g/tag/'info.json').open())
  assert meta['group'].startswith('balance')
  assert meta['group'] not in used
  used.add(meta['group'])
  paths=read([tag])
  for row in profiles(meta['group'],meta['sibling']):
   name=row['id'];r=paths[(tag,name)]
   assert meta['inputs'][name]==row['sha']
   # Exclude old controls and builds involving artificial ablations.
   choices=[t for t in sorted(r) if t not in ('v36d','v38','v38~','pathlk01','pathlk04','pathlk20')]
   assert len(choices)>=16
   yield row,tag,choices
def pack(item):
 row,tag,choices=item
 root2=g/tag
 paths=[]
 for t in choices:
  p=root2/(row['id']+'_'+t+'.out')
  a=p.read_bytes().strip()
  assert len(a.split())==row['n']
  paths.append(a)
 return row['src'].read_bytes()+b'\n'+str(len(paths)).encode()+b'\n'+b'\n'.join(paths)+b'\n'
def verify():
 a,b=list(pools(True)),list(pools(False))
 for k0 in ['family','sha']:
  first={r[k0]for r,_,_ in a};second={r[k0]for r,_,_ in b}
  assert len(first)==len(a) and len(second)==len(b) and not first.intersection(second)
 for part in [a,b]:
  print('cases',len(part),'solver outputs',sum(len(t)for _,_,t in part),'heads',sum(r['n'] for r,_,_ in part))
if __name__=='__main__':verify()
