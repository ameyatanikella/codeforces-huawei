"""At the same time budget, compare prefix completion with the usual
endgame on the identical saved route. Use one vote per generated family."""
from pathlib import Path
import collections,csv,statistics as st,sys
d=Path(__file__).parent
base='4194304'
obs=collections.defaultdict(dict)
stats=collections.defaultdict(lambda:[0.]*10)
for tag in sys.argv[1:]:
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  a=r['arm'];obs[tag,r['case']][a]=float(r['delta'])*25
  g=next((l.split()[1:]for l in r['stats'].splitlines()if l.startswith('glen ')),None)
  if not g:raise ValueError(r)
  for k,v in enumerate(g):stats[a][k]+=float(v)
allstat=list(map(sum,zip(*stats.values())))
print('cases',len(obs),'arms',len(stats),'sweeps completed legal newHigh accepted fromGlen fullchecks above',*map(int,allstat[:8]))
table=[]
for arm,u in stats.items():
 inc=collections.defaultdict(list);raw=[];win=loss=0
 for (tag,key),s in obs.items():
  if arm not in s or base not in s:continue
  x=s[arm]-s[base];win+=x>1.e-7;loss+=x<-1.e-7
  inc[tag,key[:3]].append(x);raw.append(s[arm])
 if len(inc)<3:continue
 delta=[st.mean(v)for v in inc.values()]
 m=st.mean(delta);se=st.stdev(delta)/len(delta)**.5
 table.append((m-se*.5,arm,st.mean(raw),m,se,win,loss,u[0]/len(raw),u[4],u[5],u[8]/max(u[9],1.e-12)))
print('arm         gain   change     SE      W    L sweeps moves early saved')
for _,arm,*z in sorted(table,reverse=True):
 print('%9s %+.4f %+.4f %.4f  %4d %4d   %4.1f %6d %5d %.3f'%(arm,*z))
