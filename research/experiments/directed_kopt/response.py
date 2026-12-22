"""Audit tail risk against sibling controls. No test-index matching.
Judge and local case weights use the same four control names, in matched
pairs for Dunlin. No competitor or candidate outcome determines a weight.
"""
from common import *
from scoreboard import dataset
from collections import defaultdict
from itertools import combinations
labs=['mean','vote','norm','beatAll','tail','tailRank','width','quality','similar','shrink']
def obs(x,c,a,b):
 m=st.mean(c);d=25*(x-m);u=25*(x-max(c));v=25*(x-min(c))
 # The fixed denominators stabilize ties and trios of nearly equal controls.
 scale=.3+25*st.pstdev(c)
 churn=min(2.,.15+abs(a-b)*25)
 vote=lambda t:(t>1.e-7)-(t< -1.e-7)
 qs=(m-36.55)/6.96
 return (d,st.mean(vote(x-y) for y in c),d/scale,25*(x>max(c)+1.e-7),max(u,0.),vote(u)*(u>0)-vote(-v)*(v<0),d*churn,d*(.25+.75*(m>35)),d*math.exp(-.5*qs**2),min(.85,max(-.85,d)))
def vec(x):
 raw=[float(t)for t in x]
 return [st.mean(raw),st.stdev(raw)/len(raw)**.5]
def actual():
 d=dataset();names='dunlin dunlin00a spoonbill spoonbillb 403035776 403036636'.split()
 refs=list(zip(*(d[n]['v']for n in names)))
 ans={}
 for n,z in d.items():
  if not n.startswith('pathlk'):continue
  rows=[obs(x,[(u+v)/2,(s+t)/2,(p+q)/2],u,v)for x,(u,v,s,t,p,q)in zip(z['v'],refs)]
  ans[n]=[st.mean(u)for u in zip(*rows)]
 return ans
def panels():
 data=defaultdict(lambda:defaultdict(list))
 for path in sorted(g.glob('lk*/info.json')):
  tag=path.parent.name
  if tag in ('lkcarrier_a','lkmix_a')or(f/(tag+'_clock.csv')).exists():continue
  meta=json.load(path.open())
  if not meta.get('clocks') or not 3.4<=meta['tl']<=3.8:continue
  if not all(x in meta['tags']for x in ['dunlin~','spoonbill','judge403035776']):continue
  keys=[x for x in meta['tags']if x.startswith('pathlk')and x[6:].isdigit()]
  if not keys or not(f/(tag+'.csv')).exists():continue
  lines=defaultdict(dict)
  for r in csv.DictReader((f/(tag+'.csv')).open()):lines[r['id']][r['tag']]=r
  if len(lines)!=25 or any(len(v)!=len(meta['tags']) for v in lines.values()):continue
  for case,line in lines.items():
   a,b=map(lambda t:float(line[t]['points']),('dunlin','dunlin~'))
   def value(t):return st.mean(float(line[k]['points'])for k in [t,t+'~']if k in line)
   controls=[(a+b)/2,value('spoonbill'),value('judge403035776')]
   for arm in keys:
    data[arm][line[arm]['family']].append(obs(value(arm),controls,a,b))
 return {arm:[list(map(st.mean,zip(*cell)))for cell in cases.values()]for arm,cases in data.items()}
def pair(x,y):
 c=[(x[i]-x[j])*(y[i]-y[j])for i,j in combinations(range(len(x)),2)]
 return st.correlation(x,y),sum(v>0 for v in c)/max(1,sum(v!=0 for v in c))
def summarize(m=50):
 now=actual();pool=panels()
 arms=sorted(n for n in pool if n in now and len(pool[n])>=m)
 print('all',len(arms),'minimum',m)
 for n in arms:
  y=now[n];x,d,h,u,t=[vec(v)for v in list(zip(*pool[n]))[:5]]
  print(n[-2:],len(pool[n]),'CF %+.3f lab %+.3f(%0.3f) vote%+.3f high%.2f tail%.3f'%(y[0],*x,d[0],u[0],t[0]))
 for i,l in enumerate(labs):
  line=[l]
  for subset in [arms,[n for n in arms if int(n[6:])>=26]]:
   if len(subset)<3:continue
   x=[st.mean(q[i]for q in pool[n])for n in subset]
   y=[now[n][0]for n in subset];z=[now[n][i]for n in subset]
   a,b=pair(x,y);line.append('%.2f acc%.0f%% same%.2f'%(a,b*100,pair(x,z)[0]))
  print(*line)
if __name__=='__main__':summarize(int(sys.argv[1])if len(sys.argv)>1 else 50)
