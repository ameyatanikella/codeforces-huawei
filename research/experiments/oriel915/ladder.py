"""Summarize only fully scored paired blocks, keeping each timing arm identifiable."""
from bench import *
import re
def calc(minsize=0):
 out=[]
 for filename in sorted(D.glob('*.csv')):
  groups=collections.defaultdict(lambda:collections.defaultdict(list))
  for r in csv.DictReader(filename.open()):
   if r.get('status','')!='OK':continue
   if '_N' not in r['case']or int(r['case'].split('_N')[-1])<minsize:continue
   groups[re.sub(r':r[0-9]*$','',r['arm'])][r['case']].append(float(r['score']))
  if 'kagu' not in groups or 'dunlin' not in groups:continue
  common=groups['kagu'].keys()&groups['dunlin'].keys()
  for name,cases in groups.items():
   if name in ['kagu','dunlin']:continue
   q=sorted(cases.keys()&common)
   if len(q)<25:continue
   mean=lambda arm,c:st.mean(groups[arm][c])
   diff=lambda r:[25*(mean(name,k)-mean(r,k))for k in q]
   a,b=diff('kagu'),diff('dunlin')
   joint=[.5*(l+r)for l,r in zip(a,b)]
   n=len(q);mu=st.mean(joint);se=st.stdev(joint)/n**.5
   sd=min(st.mean(a),st.mean(b))
   out.append((sd-se,filename.stem,name,n,st.mean(a),st.mean(b),mu,se,st.median(joint),sum(x>1e-7 for x in joint),sum(x< -1.e-7 for x in joint)))
 return sorted(out,reverse=True)
if __name__=='__main__':
 for threshold in [0,400]:
  rows=calc(threshold)
  with (D/('ladder'+str(threshold)+'.tsv')).open('w')as f:
   w=csv.writer(f,delimiter='\t')
   w.writerow(['minMean-SE (screen only)','trial','arm','pairs','vs Kagu','vs Dunlin','vs mean','SE','median','wins','losses'])
   for row in rows:w.writerow([round(x,5)if isinstance(x,float)else x for x in row])
  print('N>=',threshold,'tests','arm','n','Kagu/Dunlin/mean ±SE median')
  for row in [q for q in rows if q[3]>=(70 if not threshold else 48)][:8]:
   print('%-12s %-24s%4d %+.3f %+.3f %+.3f %.3f %+.3f %d/%d'%row[1:])
