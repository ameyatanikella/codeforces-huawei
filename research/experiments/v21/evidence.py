import csv,glob,collections,statistics as st,math
from pathlib import Path
def read(name):
 return list(csv.DictReader(open(name)))
off=collections.defaultdict(dict)
for r in read('../../results/official_results.csv'):off[r['version']][int(r['test'])]=float(r['points'])
print('official totals',[(v,round(sum(off[v].values()),6)) for v in ['v15','v16','v17','v17_densegate','v20']])
def comp(x,y):
 return [sum(u>1.e-8 for u in y),sum(u< -1.e-8 for u in y),sum(abs(u)<=1.e-8 for u in y)]
def describe(file):
 d=collections.defaultdict(dict)
 for x in read(file):
  if not x['valid']=='1':print('invalid',file,x['arm'])
  d[x['arm']][x['file'],x['family'],x['seed']]=float(x['points'])
 for a in d:
  if a=='v20':continue
  assert d[a].keys()==d['v20'].keys()
  y=[p-d['v20'][k] for k,p in d[a].items()]
  print(file,a,len(y),*comp(0,y),round(25*st.mean(y),4),round(sum(d[a].values())*25/len(y),5),round(sum(d['v20'].values())*25/len(y),5))
for f in ['holdout.csv','full.csv','stress.csv','blind.csv','r18.csv']:
 if Path(f).exists() and len(read(f)) in (50,200,146,441,300,400):describe(f)
def screens():
 out=csv.writer(open('screens.csv','w'))
 out.writerow(['round','arm','files','valid','wins','tie','losses','avg_delta25','se_delta25','pct'])
 for i in range(1,19):
  f='fix5.csv' if i==5 else 'r%d.csv'%i
  if not Path(f).exists():break
  d=collections.defaultdict(dict)
  rows=read(f)
  for x in rows:
   d[x['arm']][x['file'],x['family'],x['seed']]=float(x['points'])
  for a in d:
   if a=='v20' or d[a].keys()!=d['v20'].keys():continue
   y=[p-d['v20'][k] for k,p in d[a].items()]
   w,l,t=comp(0,y)
   out.writerow([i,a,len(y),sum(x['valid']=='1' for x in rows if x['arm']==a),w,t,l,25*st.mean(y),25*st.stdev(y)/len(y)**.5,100*sum(y)/sum(d['v20'].values())])
screens()
