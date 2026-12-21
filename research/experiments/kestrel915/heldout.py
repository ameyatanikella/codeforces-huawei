"""Paired held-out estimate with two repeats of each control."""
import collections,statistics as st,csv,math,sys
from pathlib import Path
d=Path(__file__).parent
x=collections.defaultdict(dict)
for row in csv.DictReader((d/((sys.argv[1] if len(sys.argv)>1 else 'fresh')+'.csv')).open()):
 x[row['case']][row['solver']]=row
a=[(key,t)for key,t in x.items() if len(t)==13]
print('Complete cases',len(a))
if len(a)<6:quit()
def score(row):return float(row['points'])
def diff(row,control):
 s=score(row);v=score(control);w=(s-v)/math.log(s/v) if s!=v else v
 charge=w*(float(control['cost'])-float(row['cost']))/float(row['budget'])
 risk=w*.002*(float(control['risk'])-float(row['risk']))
 return s-v,charge,risk,s-v-charge-risk
print('version      delta   SE   vs Dunlin SE   cost    risk    quality   by family')
for k in sorted(a[0][1]):
 if k.endswith(':r'):continue
 values=[];du=[];f=collections.defaultdict(list)
 for key,t in a:
  rows=[diff(t[k],t[c])for c in ['kagu_min','kagu_min:r']]
  v=[25*st.mean(y)for y in zip(*rows)]
  values.append(v)
  du.append(25*(score(t[k])-(score(t['dunlin_min'])+score(t['dunlin_min:r']))*.5))
  f[key[:6]].append(v[0])
 cols=list(zip(*values))
 def err(z):return st.stdev(z)/math.sqrt(len(z))
 print(f'{k:12}',*(f'{q:+.3f}'for q in [st.mean(cols[0]),err(cols[0]),st.mean(du),err(du),*map(st.mean,cols[1:]),*[st.mean(f[i])for i in sorted(f)]]))
