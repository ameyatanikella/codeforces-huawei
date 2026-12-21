"""Measure final directed link overlap and distinguish changes in risk from changes in cost."""
from pathlib import Path
import sys,csv,json,math,statistics as st,collections
b=Path('bin/v45_study')
r=Path('research/results/v45')
def study(tag,writer):
 arms=json.loads((b/tag/'manifest.json').read_text())['arms']
 grouped=collections.defaultdict(dict)
 for row in csv.DictReader((r/(tag+'.csv')).open()):
  assert row['status']=='OK'
  grouped[row['name']][row['arm']]=row
 candidate='span8'if 'span8'in arms else 'release'
 stats=collections.defaultdict(list)
 for name,rows in grouped.items():
  def links(key):
   p=list(map(int,(b/tag/(name+'.'+str(arms.index(key))+'.out')).read_text().split()))
   assert sorted(p)==list(range(1,len(p)+1))
   return set(zip(p,p[1:]))
  a=links('v38_original');z=links('repeat');both=a&z
  c=links(candidate)
  def effect(k):
   u=rows[candidate];v=rows[k]
   x,y=map(float,[u['score'],v['score']])
   m=(x-y)/math.log(x/y)if abs(x-y)>1.e-8 else (x+y)/2
   risk=.002*m*(float(v['risk'])-float(u['risk']))
   cost=m*(float(v['cost'])-float(u['cost']))
   return x-y,x-y-cost-risk,cost,risk
  e=[st.mean(col)for col in zip(effect('v38_original'),effect('repeat'))]
  n=len(c)
  writer.writerow([tag,name,n+1,len(both),len(both-c),len(c-(a|z)),*e])
  stats['all'].append([n,len(both),len(both-c),len(c-(a|z)),*e])
  stats['higher risk' if e[3]<-1.e-9 else 'same/lower risk'].append([n,len(both),len(both-c),len(c-(a|z)),*e])
 for label,q in stats.items():
  n,keep,lost,fresh,*effect=map(sum,zip(*q))
  print(tag,label,len(q),'joint v38 links',keep,'dropped',lost,'outside both',fresh,'score gain cost risk',*(round(25*v/len(grouped),4) for v in effect))
with (r/'overlap.csv').open('w')as f:
 w=csv.writer(f)
 w.writerow('panel case agents common_v38 dropped_common new_to_both delta quality cost risk'.split())
 for tag in sys.argv[1:]:study(tag,w)
