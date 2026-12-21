from pathlib import Path
import csv
d=Path(__file__).parent
p=Path('bin/stride/delta_A')
z=[]
for r in csv.DictReader((d/'delta_A.csv').open()):
 if r['arm']!='meter':continue
 vals=(p/(r['case']+'_'+r['seed']+'_meter.log')).read_text().split()
 assert len(vals)==5
 z.append([r['case'],r['seed'],*map(int,vals[:4]),float(vals[4])])
assert len(z)==200
with (d/'eddy_activity.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('case seed tries accepted legal new_incumbents loggain'.split());w.writerows(z)
print('runs',len(z),'branch in',sum(r[2]>0 for r in z),'legal hits in',sum(r[4]>0 for r in z),'records in',sum(r[5]>0 for r in z))
print('tries, accepted, legal, records',*[sum(g)for g in list(zip(*z))[2:6]])
