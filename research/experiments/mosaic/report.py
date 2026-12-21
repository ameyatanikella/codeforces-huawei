"""Summaries paired across original-v38 reruns and shared input hashes."""
import csv,sys,math,statistics as st
from collections import defaultdict
from pathlib import Path
def summary(f,k1,k2):
 r=defaultdict(dict)
 for x in csv.DictReader(f.open()):
  assert 'status' not in x or x['status']=='OK'
  r[x['file']][x['arm']]=float(x['points'])
 for a in sorted(next(iter(r.values()))):
  v=[q[a] for q in r.values()]
  d=[q[a]-.5*(q[k1]+q[k2])for q in r.values()]
  n=len(v)
  print(f'{a:20}',n,'%9.4f %+.4f %.4f'%(st.mean(v)*25,st.mean(d)*25,25*st.stdev(d)/math.sqrt(n)),
       sum(z>0 for z in d),sum(z<0 for z in d),sum(z==0 for z in d))
A=Path('bin/mosaic')
print('Raw paired comparisons per 25')
summary(A/'shadowAM/scores.csv','v38','repeat')
total=0
allx=defaultdict(lambda:defaultdict(list))
paired=defaultdict(lambda:defaultdict(list))
for tag in sys.argv[1:]:
 src=Path('bin/cf_local/runs')/tag/'scores.csv'
 print(tag)
 summary(src,'v38_original','repeat38')
 blocks=defaultdict(dict)
 for x in csv.DictReader(src.open()):
  a=x['arm'].removeprefix('solver_')
  if a=='repeat38':a='v38_original'
  allx[x['input_sha']][a].append(float(x['points']))
  blocks[x['input_sha']][x['arm']]=float(x['points'])
  total+=1
 for key,row in blocks.items():
  for arm,v in row.items():
   a=arm.removeprefix('solver_')
   if a=='repeat38':a='v38_original'
   paired[key][a].append(v-.5*(row['v38_original']+row['repeat38']))
print('Total screened',total)
assert len(allx)==100
for a in sorted(next(iter(allx.values()))):
 diffs=[st.mean(x[a]) for x in paired.values()]
 print(a,'rounds',len(next(iter(allx.values()))[a]),'average paired across same 100',round(25*st.mean(diffs),5))
d=[max(max(z)for z in x.values())-st.mean(x['v38_original'])for x in allx.values()]
print('Hindsight upper bound for choice among these outputs only',round(25*st.mean(d),5))
