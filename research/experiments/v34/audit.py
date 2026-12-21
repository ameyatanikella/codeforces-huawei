"""Replay the prior selection rule with contemporaneous controls. No v28 material."""
from pathlib import Path
import statistics as st,collections,random,csv,math
r=Path('../../results')
q=collections.defaultdict(dict)
for row in csv.DictReader(open(r/'official_results.csv')):
 q[row['version']][int(row['test'])]=float(row['points'])
def L(a):return q[a if a!='v25'else 'v25_g20']
def report(a,b,p,kind):
 actual=[L(a)[i]-L(b)[i]for i in range(1,26)]
 delta=[st.mean(p[i])for i in range(1,26)]
 z=[(x,y)for x,y in zip(delta,actual)if x*y]
 se=5*st.stdev(delta)
 line=[a,b,kind,sum(delta),sum(actual),sum(delta)-sum(actual),se,st.correlation(delta,actual),len(z),sum(x*y>0 for x,y in z),sum(abs(x-y)for x,y in zip(delta,actual))/25]
 w.writerow(line)
 print(a,kind,*[round(x,4)for x in line[3:]])
 return line
with open('history.csv','w')as f:
 w=csv.writer(f);w.writerow('candidate reference basis estimated observed error se correlation comparable same_sign mae'.split())
 tab=[]
 for a,b in [('v23','v22'),('v24','v23'),('v25','v24'),('v26b','v25'),('v27b','v26b'),('v33b','v27b'),('v33c','v27b')]:
  p=collections.defaultdict(list)
  for x in csv.DictReader(open(r/(a+'_default_time.csv'))):
   p[int(x['local_instance'].split('_')[1])].append(float(x[a+'_points'])-float(x[b+'_points']))
  tab.append(report(a,b,p,'standard'))
  if a in ['v33b','v33c']:
   for x in csv.DictReader(open(r/'v33_judge_scorecard.csv')):
    p[int(x['test'])].extend(float(x[a+'_fresh'+j+'_delta'])for j in '45')
   report(a,b,p,'three')
 print('standard sign match',sum(e[3]*e[4]>0 for e in tab),len(tab),'mean absolute error',st.mean(abs(e[5])for e in tab))
def noise():
 samples=collections.defaultdict(dict)
 for r in csv.DictReader(open('baseline.csv')):
  assert r['valid']=='1'
  samples[int(r['profile']),r['group']][r['arm']]=float(r['points'])
 for g in ['legacy','alt','chain','free','all']:
  z=[d for (i,k),d in samples.items()if g==k or g=='all']
  v=[d['repeat']-d['v27b']for d in z]
  print(g,len(z),'range20',round(25*st.mean((d['repeat']+d['v27b'])/2-d['v20']for d in z),4),'repeat',round(st.mean(v)*25,4),'mean abs',round(st.mean(map(abs,v)),4),'SD25',round(st.stdev(v)*5,4),'ties',v.count(0))
noise()
