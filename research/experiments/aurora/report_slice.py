from pathlib import Path
import statistics as st,sys,csv
from collections import defaultdict
p=Path(__file__).parent
labels={r['case']:r for r in csv.DictReader((p/'slices.csv').open())}
for tag in sys.argv[1:]:
 cases=defaultdict(lambda:defaultdict(dict))
 for r in csv.DictReader((p/(tag+'.csv')).open()):
  cases[r['case']][r['arm']][r['seed']]=float(r['points'])
 with (p/(tag+'_boundary.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow('case kind side arm seeds delta_mean delta_min_seed mean abs_repeat_diff'.split())
  for i,x in sorted(cases.items()):
   t=labels[i];refs=[x[k]for k in ['summit','repeat']if k in x]
   for arm,v in x.items():
    if arm in ['summit','repeat','v36d','v38']:continue
    assert len(v)==4
    mean=st.mean(v.values());diff=mean-st.mean(st.mean(z.values())for z in refs)
    a=abs(st.mean(refs[0].values())-st.mean(refs[-1].values()))
    worst=min(v.values())-st.mean(min(z.values())for z in refs)
    w.writerow([i,t['kind'],t['location'],arm,len(v),diff,worst,mean,a])
    print('%s : %-9s %-9s mean %+.5f low %+.5f noise %.5f'%(i,t['kind'],arm,diff,worst,a))
