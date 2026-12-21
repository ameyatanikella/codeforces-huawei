"""Seed-stratified, paired comparison on equally weighted independent families."""
import csv,sys,statistics as st,math
from pathlib import Path
from collections import defaultdict
from four import seeds
root=Path(__file__).parent
def rows(tag):
 x=defaultdict(dict)
 for row in csv.DictReader((root/(tag+'.csv')).open()):x[row['arm']][row['case'],int(row['seed'])]=float(row['points'])
 return x
def report(arm,pairs):
 byfam=defaultdict(list)
 for tag,base in pairs:
  x=rows(tag)
  cases=sorted(set(f for f,i in x[arm]))
  assert len(cases)==50
  for f in cases:
   y=[x[arm][f,i]for i in seeds]
   controls=[[x[c][f,i]for i in seeds]for c in base]
   z=[t-st.mean(v[j]for v in controls)for j,t in enumerate(y)]
   byfam[f[:3]].append([st.mean(z),min(y)-st.mean(min(v)for v in controls),*z])
 assert len(byfam)==25
 m=[[st.mean(col)for col in zip(*r)]for f,r in sorted(byfam.items())]
 a=[sum(row)for row in zip(*m)]
 e=5*st.stdev(row[0]for row in m)
 n=sum(r[0]>1e-7 for r in m);l=sum(r[0]<-1e-7 for r in m)
 return [arm,'+'.join(k for k,b in pairs),*map(lambda t:round(t,6),a),round(e,6),round(a[0]-2.064*e,6),round(a[0]+2.064*e,6),n,l]
if __name__=='__main__':
 with (root/'transfer.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow(['version','tests','mean_delta25','worst_delta25',*seeds,'family_se','lo_approx95','hi_approx95','wins','losses'])
  for conf in sys.argv[1:]:
   label,d,h=conf.split('/')
   opts=[(tag,['summit','repeat'])for tag in [d,h]]
   for pair in ([opts[0]],[opts[1]],opts):
    q=report(label,pair);print(*q);w.writerow(q)
