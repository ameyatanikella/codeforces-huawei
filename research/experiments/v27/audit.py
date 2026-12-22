from decimal import Decimal as D
from pathlib import Path
import collections,csv,statistics as st
p=Path('../../results/official_results.csv')
a=[x.split() for x in open("posted.txt")];assert len(a)==25 and all(len(z)==3 for z in a)
r=list(csv.DictReader(p.open()))
for h,v in [(0,'v26b')]:
 q=[dict(zip(r[0].keys(),[v,str(i+1)]+x[h:h+3]))for i,x in enumerate(a)]
 prev=[x for x in r if x['version']==v]
 if not prev:
  assert p.read_bytes().endswith(b'\n')
  with p.open('a',newline='')as f:csv.DictWriter(f,list(r[0]),lineterminator='\n').writerows(q)
 else:assert prev==q
 print(v,'ms mean/max',st.mean(int(z[h])for z in a),max(int(z[h])for z in a),'MB',max(int(z[h+1])for z in a))
z=collections.defaultdict(dict)
for t in csv.DictReader(p.open()):z[t['version']][int(t['test'])]=D(t['points'])
I=range(1,26)
A,B,C=z['v26b'],z['v25_g20'],z['v25_g23']
for x,y in [(A,B),(A,C),(A,z['v20']),(B,C)]:
 d=[x[i]-y[i]for i in I]
 print('total gain gap W/L/T SE',sum(x.values()),sum(d),914-sum(x.values()),*[sum(k for k in l)for l in ([m>0 for m in d],[m<0 for m in d],[m==0 for m in d])],round(st.stdev(d)*5,4))
 print('largest',sorted([(float(t),i)for i,t in zip(I,d)],key=lambda q:-abs(q[0]))[:5])
print('best-by-case',sum(max(x.get(i,0)for x in z.values())for i in I))
with open('../../results/scorecards/v26b_official.csv','w')as f:
 w=csv.writer(f);w.writerow('test v26b v25_g20 v25_g23 delta_g20 delta_g23 time_ms mem_mb best_recorded'.split())
 for i,t in zip(I,a):w.writerow([i,A[i],B[i],C[i],A[i]-B[i],A[i]-C[i],t[0],t[1],max(x.get(i,0)for x in z.values())])
