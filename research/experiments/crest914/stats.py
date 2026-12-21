import sys,csv,statistics as st
from collections import defaultdict
for tag in sys.argv[1:]:
 D=defaultdict(dict)
 for r in csv.DictReader(open('research/experiments/crest914/'+tag+'.csv')):D[r['name']][r['case']]=float(r['points'])
 for name,rows in sorted(D.items()):
  if name=='base':continue
  diff=[v-D['base'][p] for p,v in sorted(rows.items()) if p in D['base']]
  n=len(diff)
  if n>1:print(tag,name,n,'W/L',sum(x>1e-7 for x in diff),sum(x< -1e-7 for x in diff),'delta25 %.4f se %.4f'%(25*st.mean(diff),25*st.stdev(diff)/n**.5),'range %.3f %.3f'%(min(diff),max(diff)))
