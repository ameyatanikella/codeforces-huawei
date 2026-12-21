from pathlib import Path
from collections import defaultdict,Counter
import statistics as st,csv,math,sys
tag=sys.argv[1] if len(sys.argv)>1 else 'quarry100'
root=Path('bin/cf_local/runs')/tag
raw=list(csv.DictReader((root/'scores.csv').open()))
groups=defaultdict(dict)
for r in raw:
 assert r['arm'] not in groups[r['file']]
 groups[r['file']][r['arm']]=r
names=sorted(set(r['arm'] for r in raw))
rows={k:a for k,a in groups.items() if len(a)==len(names)}
print('matched',len(rows),'rows',len(raw),'status',dict(Counter(x['status'] for x in raw)))
if len(rows)<2:quit()
for f,a in rows.items():assert len({x['input_sha'] for x in a.values()})==1
v38=('v38_original','repeat38')
def score(x):return float(x['points'])
def compare(name,others):
 stats=[]; profiles=defaultdict(list)
 for f,a in rows.items():
  r=a[name];v=score(r)
  diff=cost=risk=0.
  for k in others:
   o=a[k];u=score(o)
   assert min(u,v)>0
   w=((u-v)/math.log(u/v) if u!=v else u)/len(others)
   diff+=(v-u)/len(others)
   cost+=(int(o['cost'])-int(r['cost']))*w/int(o['B'])
   risk+=(float(o['E'])-float(r['E']))*.002*w
  profiles[f[:3]].append(diff)
  stats.append([v,diff,diff-cost-risk,cost,risk,float(r['rss']),float(r['virtual_wall'])])
 m=lambda j:25*st.mean(x[j] for x in stats)
 d=[x[1]for x in stats]
 se=25*st.stdev(d)/len(d)**.5
 pmeans={k:st.mean(vals) for k,vals in sorted(profiles.items())}
 print('%-11s %8.4f %+.4f (%.4f) %+6.3f %+6.3f %+6.3f  %2d/%2d/%2d %.2f %.3f'%(name,m(0),m(1),se,m(2),m(3),m(4),sum(x>0 for x in d),sum(x<0 for x in d),sum(x==0 for x in d),max(x[5]for x in stats),max(x[6]for x in stats)))
 if len(rows)==100 and others==v38 and name not in v38:
  print('  grouped SE %.4f'% (5*st.stdev(pmeans.values())), 'lowest', min((round(v,4),k) for k,v in pmeans.items()), 'highest', max((round(v,4),k) for k,v in pmeans.items()))
  if 'detail' in sys.argv:print(' '.join('%s %+.4f'%(k,v)for k,v in pmeans.items()))
print('vs paired v38  per25  delta(SE)   link   cost   risk     W/L/T   MiB    sim')
for key in names:compare(key,v38)
if 'v36c' in names:
 print('vs v36c')
 for key in names:
  if key not in (*v38,'v36c','v36d'):compare(key,['v36c'])
if len(rows)==100:
 for keys in (names,[k for k in names if k not in (*v38,'v36c','v36d')]):
  if not keys:continue
  perfect=.25*sum(max(score(a[k])for k in keys)-st.mean(score(a[k])for k in v38)for a in rows.values())
  print('hindsight selection','/'.join(keys),'%+.4f per 25'%perfect)
