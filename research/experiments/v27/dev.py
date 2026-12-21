import csv,math,statistics as st,collections,sys
from pathlib import Path
d=collections.defaultdict(dict)
def pairs(number,arm):
 f=Path(f's{number}.csv')
 x=collections.defaultdict(dict)
 for row in csv.DictReader(f.open()):
  assert row['valid']=='1'
  x[row['family'],row['file']][row['arm']]=row
 for (fam,name),r in x.items():
  a=r[arm];b=r['v26b']
  val=float(a['points'])-float(b['points'])
  key=name.split('_')[1] if fam.startswith('proxy') else (fam,name)
  d[key][number]=val
 return [r[arm]for r in x.values()]
for n,arm in [(7,'lab:CT=.6:FOC=3:LIFE=17'),(10,'lab:BACK=0'),(12,'lab')]:
 a=pairs(n,arm)
 print(n,len(a))
a=[v for group in d.values() for v in group.values()]
avg=st.mean(a);se=(sum((sum(v.values())-len(v)*avg)**2 for v in d.values())*len(d)/(len(d)-1))**.5/len(a)
print('screened',len(a),len(d),avg*25,se*25)
