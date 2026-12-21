from pathlib import Path
import csv,statistics as st,sys
from collections import defaultdict
root=Path('bin/cf_local/runs')
tags=sys.argv[1:]
A=defaultdict(lambda:defaultdict(dict))
for tag in tags:
 for x in csv.DictReader((root/tag/'scores.csv').open()):
  assert x['status']=='OK';A[x['input_sha']][tag][x['arm']]=float(x['points'])
assert len(A)==100
print('Within-input averages, per 25. SE over 100 mean paired differences, repeated inputs counted once.')
for arm in ('chronochoice','chronos','arcmarket','v36d'):
 d=[]
 for job in A.values():
  g=[]
  for r in job.values():
   if arm in r or 'solver_'+arm in r:
    g.append(r.get(arm,r.get('solver_'+arm))-(r['v38_original']+r['repeat38'])*.5)
  if g:d.append(st.mean(g))
 if d:print(arm,len(d),round(st.mean(d)*25,5),round(st.stdev(d)*2.5,5),sum(x>0 for x in d),sum(x<0 for x in d))
