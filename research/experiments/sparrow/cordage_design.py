"""Matched complementary interventions on random orthogonal columns.
Assign columns independently for each input before scoring."""
import sys,random,os,json,hashlib
from pathlib import Path
from coast import profile,generate
d=Path(__file__).parent;b=Path('bin/sparrow')
settings=[('sandstone',75440707),('tideline',78644211),('pumice',81560169),('cliffside',84856339)]
def masks(seed):
 g=random.Random(2971117057^seed)
 columns=list(range(16));g.shuffle(columns);phase=g.randrange(1<<16)
 patterns=[phase^sum(((i&v).bit_count()%2)<<k for k,v in enumerate(columns))for i in range(16)]
 v=[w for p in patterns for w in (p,p^65535)]
 g.shuffle(v)
 return v
def verify(v):
 assert len(set(v))==32
 assert all((x^65535)in v and 0<=x<65536 for x in v)
 for i in range(16):
  assert sum(x>>i&1 for x in v)==16
  for j in range(i):
   assert sum((x>>i&1)*(x>>j&1)for x in v)==8
def build():
 for name,seed in settings:
  z=profile(name,seed)
  target=b/name
  if not (target/'manifest.json').exists():generate(z,seed,1,str(target),6)
  rows=json.load(open(target/'manifest.json'))['cases']
  assert len(rows)==25
  design={}
  for q in rows:
   p=q['id'];v=masks(seed+int(p[1:3]))
   assert hashlib.sha256((target/(p+'.in')).read_bytes()).hexdigest()==q['sha']
   verify(v);design[p]=v
  body=dict(panel=name,seed=seed,patterns=design,parameters=z)
  out=d/('cordage_'+name+'.json')
  if out.is_file():assert json.load(open(out))==body
  else:
   with out.open('x')as fh:json.dump(body,fh,indent=1)
  print(name,'ready',flush=True)
if __name__=='__main__':
 for _,seed in settings:
  for k in range(1,26):verify(masks(seed+k))
 print('Verified 100 orthogonal assignments and their reversed-sign pairs.')
 if 'build'in sys.argv:build()
