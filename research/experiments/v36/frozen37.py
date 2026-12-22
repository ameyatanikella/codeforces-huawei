"""Post-search replays on the same initial state and saved history.
Aggregate by profile to retain all dependencies between arms and siblings.
"""
import csv,collections as co,math,random,statistics as st,hashlib,sys
from pathlib import Path
from cftrial import OUT,RESEARCH,sha
from cfbench.effects import interval
base=RESEARCH/'results/v37'
specs=[
 ('det37first','Beam diversity','determinant37:REWARD=0',13),
 ('demand37first','Deadline feasibility','dforce37:DUECOUNT=0:TIGHTEN=0',11),
 ('height37first','Almost-increasing orders','dheight37:CROSSMAX=127:FILL=0:CROSSPAY=0',13),
 ('suffix37first','Optimistic suffix','dguide37:GUIDE=0',13)]
def calc(tag,title,sham,arms):
 names=co.defaultdict(dict)
 with open(tag+'.csv')as f:
  for row in csv.DictReader(f):
   s=row['file'];a=row['arm'];assert a not in names[s];names[s][a]=row
   assert float(row['finish'])>=float(row['start'])-1e-8
 assert len(names)==150 and all(len(t)==arms for t in names.values())
 keys=sorted(names);group=co.defaultdict(list)
 for k in keys:
  group[k.split('_')[1]].append(k)
  assert len(set(r['start']for r in names[k].values()))==1
  assert all(len(r['hash'])==64 for r in names[k].values())
 assert len(group)==25 and all(len(t)==6 for t in group.values())
 ctl='dpost37'
 def d(k,a,c=ctl):return float(names[k][a]['finish'])-float(names[k][c]['finish'])
 def sg(y):return (y>1e-9)-(y< -1e-9)
 def speed(k,a):
  v=names[k][a]
  return (float(v['scans'])+.5)/(float(v['elapsed'])+1.e-9)
 def row(a):
  changes=[d(k,a)for k in keys]
  fam=[st.fmean(d(k,a)for k in h) for h in group.values()]
  init=25*st.fmean(float(t[a]['finish'])-float(t[a]['start'])for t in names.values())
  wlt='/'.join(str(sum(sg(z)==h for z in changes))for h in (1,-1,0))
  lo,hi=interval(fam)
  speedratio=math.exp(st.fmean(math.log(speed(k,a)/speed(k,ctl)) for k in keys if float(names[k][ctl]['elapsed'])>0))
  return dict(tag=tag,group=title,arm=a,advance=init,delta=sum(fam),lo=lo,hi=hi,sham=25*st.fmean(d(k,a,sham)for k in keys),
              worst=min(changes),wlt=wlt,rate=speedratio,won=sum(float(t[a]['won'])for t in names.values()))
 methods=list(names[keys[0]].keys())
 values=[row(a)for a in sorted(methods)]
 output=sorted(values,key=lambda x:-x['delta'])
 active=[a for a in methods if a not in (ctl,sham)]
 test=[]
 for n in range(6):
  one={group[f][n]for f in group}
  best=max(sorted(active),key=lambda a:sum(d(k,a)for k in keys if k not in one))
  test.append(sum(d(k,best)for k in sorted(one)))
 fam=[st.fmean(d(k,a)for k in v for a in active)for v in group.values()]
 lo,hi=interval(fam)
 print(tag, 'arms', len(active), 'mean',round(sum(fam),5),'best',output[0]['arm'],round(output[0]['delta'],5),'held',round(st.fmean(test),5))
 text=[f'## {title}','',f'The {len(active)} active settings averaged {sum(fam):+.5f} against the v36d component, with a family interval of {lo:+.5f} to {hi:+.5f}. Selecting one on five of the six draws and rotating the remaining draw through evaluation gives {st.fmean(test):+.5f}. This uses the exact same set of initial states. The disabled variant is {sham}.','',
       '| Setting | Gain from input | Change vs v36d | 95% family interval | vs disabled | W/L/T | Worst input | Relative scans/s |',
       '|---|---:|---:|---:|---:|---:|---:|---:|']
 for v in output:
  text+=['| {arm} | {advance:.5f} | {delta:+.5f} | {lo:+.5f} to {hi:+.5f} | {sham:+.5f} | {wlt} | {worst:+.5f} | {rate:.3f} |'.format(**v)]
 text+=['',f'[Paired measurements](../../experiments/v36/{tag}.csv) with SHA-256 `{sha(Path(tag+".csv"))}`.','']
 return output,text
def main():
 text=['# Holding the initial search fixed','',
 'Each test starts from the same 150 archived states, with six draws from each of 25 families. Six cases with no saved history keep their initial solution in every arm. The control is the [v36d](../../sources/former_names/solver_v36d.cpp) regional beam loaded by [dpost37.py](../../experiments/v36/dpost37.py). The histories predate that release. These are component diagnostics. They cannot predict the final judge score. Each component gets 325 ms, randomized within input. Each final order is checked with the original scorer.','',
 'Points are per 25 cases. The reported intervals resample whole families 8,000 times without adjustment for multiple settings. W/L/T counts differences larger than 1e-9 in absolute value. Relative speed is the geometric mean of the ratios of scans per second using a half-count on both arms and excluding instances with no run. Worst input is the largest individual regression. The initial score differs across cases and is identical across arms on each one. See the [full summary](frozen.csv).','']
 rows=[]
 for spec in specs:
  if Path(spec[0]+'.csv').is_file() and sum(1 for _ in open(spec[0]+'.csv'))==1+150*spec[-1]:
   a,b=calc(*spec);rows.extend(a);text.extend(b)
 assert rows
 with (base/'frozen.csv').open('w',newline='')as f:
  w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
 (base/'frozen.md').write_text('\n'.join(text)+'\n')
if __name__=='__main__':main()
