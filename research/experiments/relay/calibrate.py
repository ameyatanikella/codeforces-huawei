from collections import defaultdict,Counter
from pathlib import Path
import csv,statistics as st,math,sys
tag=sys.argv[1] if len(sys.argv)>1 else 'relay100'
rows=list(csv.DictReader(open('bin/cf_local/runs/'+tag+'/scores.csv')))
arms=sorted({x['arm'] for x in rows})
data=defaultdict(dict)
for r in rows:data[r['file']][r['arm']]=r
data={k:r for k,r in data.items() if len(r)==len(arms)}
print('complete',len(data),'n',len(rows),dict(Counter(x['status'] for x in rows)))
def show(key,controls):
 v=[];profiles=defaultdict(list)
 for case,rs in data.items():
  if key not in rs:continue
  p=rs[key];a=float(p['points']);delta=cost=risk=0.
  for j in controls:
   b=rs[j];q=float(b['points'])
   if min(q,a)<=0:raise Exception((case,key,j))
   rate=(a-q)/math.log(a/q) if a!=q else a
   delta+=(a-q)/len(controls)
   cost+=rate*(int(b['cost'])-int(p['cost']))/int(b['B'])/len(controls)
   risk+=.002*rate*(float(b['E'])-float(p['E']))/len(controls)
  v.append([a,delta,delta-cost-risk,cost,risk,float(p['rss']),float(p['virtual_wall'])])
  profiles[case[:3]].append(delta)
 if len(v)<2:return
 m=lambda j:25*st.mean(x[j] for x in v)
 dif=[x[1] for x in v]
 print(key, 'vs',','.join(controls), '%8.4f %+.4f se %.4f quality %+.4f cost %+.4f risk %+.4f %d/%d/%d rss %.2f time %.3f worst'%(m(0),m(1),25*st.stdev(dif)/len(v)**.5,m(2),m(3),m(4),sum(x>0 for x in dif),sum(x<0 for x in dif),sum(x==0 for x in dif),max(x[5] for x in v),max(x[6] for x in v)),min((round(st.mean(a),4),k) for k,a in profiles.items()))
 if key in ('relay','solver_weave_short') and len(controls)==2 and 'detail' in sys.argv:print(' '.join('%s %+.4f'%(k,st.mean(x)) for k,x in sorted(profiles.items())))
if len(data)>1 and 'repeat38' in arms:
 for k in arms:show(k,['v38_original','repeat38'])
 if 'noArchive' in arms:show('relay',['noArchive'])
 if 'solver_weave_short' in arms:show('solver_weave_short',['relay'])
