import csv,sys,statistics as st
from collections import defaultdict
for filename in sys.argv[1:]:
 s=defaultdict(dict)
 for r in csv.DictReader(open(filename)):
  s[r['arm'] if r['rep']!='3' else 'repeat'][int(r['case'])]=float(r['score'])
 print(filename)
 for a in sorted(s):
  if a in ['spinnaker','v36d','v38_original']:continue
  ref='v38_original' if a=='repeat' else 'spinnaker'
  d=[s[a][i]-s[ref][i] for i in sorted(s[a]) if i in s[ref]]
  if len(d)<2:continue
  print(a,len(d),sum(x>1e-8 for x in d),sum(x<-1e-8 for x in d),'total %.4f SE %.4f'%(sum(d),st.stdev(d)*len(d)**.5), 'vs controls',*[round(sum(s[a][i]-s[b][i] for i in s[a] if i in s[b]),3) for b in ('v36d','v38_original','repeat')])
  if a!='repeat':print(' '.join('%+.3f'%x for x in d))
