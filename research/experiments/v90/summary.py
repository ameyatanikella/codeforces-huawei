import csv,sys,collections,math,statistics as st
from pathlib import Path
for tag in sys.argv[1:]:
 data=collections.defaultdict(dict)
 for r in csv.DictReader(open('bin/cf_local/runs/'+tag+'/scores.csv')):
  assert int(r['valid']) and r['status']=='OK'
  data[r['file']][r['arm']]=r
 for a in sorted({k for d in data.values() for k in d}):
  rows=[]
  for f,d in data.items():
   if len(d)!=4:continue
   v=d[a];p=float(v['points']);total=[0.,0.,0.]
   for arm in ('v38_original','repeat38'):
    b=d[arm];base=float(b['points']);q=(p-base)/math.log(p/base) if abs(p-base)>1e-9 else p
    dc=(int(b['cost'])-int(v['cost']))/int(v['B'])*q
    dr=.002*(float(b['E'])-float(v['E']))*q
    for i,t in enumerate((p-base-dc-dr,dc,dr)):total[i]+=.5*t
   rows.append((f,*total,sum(total),p))
  if len(rows)<2:continue
  worst=min((st.mean(x[-2] for x in rows if x[0][:3]==k),k) for k in set(x[0][:3] for x in rows))
  print('|',a,'|',len(rows),'|',' | '.join('%+.4f'%(25*st.mean(x[j] for x in rows)) for j in range(1,5)),'| %.4f | %s %+.4f |'%(25*st.stdev(x[-2] for x in rows)/len(rows)**.5,worst[1],worst[0]))
