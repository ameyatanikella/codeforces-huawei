from report import *
import re
summary('screen')
summary('fixes')
summary('holdout','vanilla',20000)
summary('holdout','gap@2:CUT=0',20000)
for f in ['screen','holdout']:
 rows=get(f)
 for label in sorted(set(r['solver'] for r in rows)):
  rs=[r for r in rows if r['solver']==label]
  its=[int(re.search(r'(?:iters=|rep \d )(\d+)',r['detail'])[1]) for r in rs]
  print(f,label,len(rs),'iterations M',min(its)/1e6,st.median(its)/1e6,max(its)/1e6)
  if label.startswith('rep'):
   v=[r['detail'].split('|')[0].split() for r in rs]
   if sum(int(r[4]) for r in v):print('swaps',sum(int(r[3]) for r in v)/sum(int(r[4]) for r in v),'median passages',st.median(int(r[6]) for r in v))
  if label.startswith('gap'):
   v=[r['detail'].split('|')[0].split() for r in rs]
   print('mean accepted hops per excursion',sum(int(r[2]) for r in v)/sum(int(r[1]) for r in v),'improve fraction',sum(int(r[3]) for r in v)/sum(int(r[1]) for r in v))
for f in ['screen','fixes','jumps','focus','holdout']:
 rows=get(f);print(f,len(rows),'all positives',all(float(r['points'])>0 for r in rows),'max elapsed',max(float(r['detail'].split('time=')[1]) for r in rows))
