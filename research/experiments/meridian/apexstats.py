from panel import *
for tag in sys.argv[1:]:
 rows=defaultdict(dict)
 for r in csv.DictReader(open('research/experiments/apex915/'+tag+'.csv')):
  if r['status']=='OK':rows[r['case']][r['arm']]=(float(r['points']),float(r['sec']))
 names=sorted({a for v in rows.values()for a in v})
 print(tag,'N',len(rows),'complete groups, score per 25 vs Dunlin, SE W/L/T s')
 for name in names:
  y=[];tm=[]
  for k,v in rows.items():
   if not all(x in v for x in ('dunlin','dunlin:r',name)):continue
   p,t=v[name];tm.append(t)
   y.append((p-.5*sum(v[n][0]for n in ('dunlin','dunlin:r')))*25)
  if len(y)<2:continue
  n=len(y);w=sum(x>1.e-7 for x in y);l=sum(x< -1.e-7 for x in y)
  print('%14s %3d %+.4f %.3f %d/%d/%d %.3f'%(name,n,st.mean(y),st.stdev(y)/n**.5,w,l,n-w-l,st.mean(tm)))
