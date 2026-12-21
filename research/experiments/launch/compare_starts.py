from pathlib import Path
import statistics as st,csv,sys
from collections import defaultdict, Counter
root=Path('bin/launch')
pool=defaultdict(dict);ref=defaultdict(list)
for t in ('duo100','starters100'):
 for a in csv.DictReader((root/t/'scores.csv').open()):
  f,x,k=a['file'],float(a['points']),a['arm']
  if k=='v36d':continue
  if k in ('v38','repeat'):ref[f].append(x);continue
  log=(root/t/(k+'_'+f+'.log')).read_text().splitlines()
  seed=next(float(t.split()[3])for t in log if t.startswith('seed '))
  pool[f][k]=(seed,x)
assert len(pool)==100 and all(len(v)==5 for v in pool.values())
out=defaultdict(list);choices=[]
for f,pp in pool.items():
 b=st.mean(ref[f]);high=max(pp,key=lambda k:pp[k][0]);low=min(pp,key=lambda k:pp[k][0])
 choices.append(high)
 z=[x-b for _,x in pp.values()]
 out['highest opening'].append(pp[high][1]-b)
 out['lowest opening'].append(pp[low][1]-b)
 out['average'].append(st.mean(z));out['highest final'].append(max(z))
 out['comparison'].append(pp[high][1]-pp[low][1])
print('5 different constructors, four original controls per case')
print('largest starting score',Counter(choices))
for label,z in out.items():print(label,'%+.5f SE %.5f'%(25*st.mean(z),2.5*st.stdev(z)))
for t in sys.argv[1:]:
 for a in csv.DictReader((Path('bin/cf_local/runs')/t/'scores.csv').open()):
  f,x,k=a['file']+'_12345',float(a['points']),a['arm']
  if k=='v36d':continue
  if k in ('v38_original','repeat38'):ref[f].append(x);continue
  pool[f][k]=(0.,x)
print('All outputs',len(next(iter(pool.values()))),'versions;',len(next(iter(ref.values()))),'originals')
for i in [False,True]:
 gaps=[]
 for f,v in pool.items():
  a=[x for _,x in v.values()]+(ref[f]if i else [])
  gaps.append(max(a)-st.mean(ref[f]))
 print('Including controls' if i else 'Candidates alone','highest final %+.5f'%(25*st.mean(gaps)))
