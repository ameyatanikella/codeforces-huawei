from pathlib import Path
import csv,sys,statistics as st,collections,math
z=collections.defaultdict(dict)
for name in sys.argv[1:]:
 for x in csv.DictReader(open('bin/cf_local/runs/'+name+'/scores.csv')):
  assert x['status']=='OK'
  z[name,x['file']][x['arm']]=float(x['points'])
for arm in sorted(set.intersection(*(set(x)for x in z.values()))):
 if arm in ['repeat38','v38_original']:continue
 for ref in ['v38mean','v39b','sundial','v36d','altitude']:
  if ref==arm or ref!='v38mean' and any(ref not in r for r in z.values()):continue
  diffs=collections.defaultdict(list);l=[]
  for (t,f),r in z.items():
   d=r[arm]-((r['repeat38']+r['v38_original'])*.5 if ref=='v38mean' else r[ref])
   diffs[f[:3]].append(d);l.append(d)
  print('%-10s vs %-10s n=%d %.4f delta %+.4f SE %.4f grouped SE %.4f W/L/T %d/%d/%d'%(arm,ref,len(l),st.mean(r[arm]for r in z.values())*25,st.mean(l)*25,25*st.stdev(l)/math.sqrt(len(l)),5*st.stdev(map(st.mean,diffs.values())),sum(x>0 for x in l),sum(x<0 for x in l),l.count(0)))
