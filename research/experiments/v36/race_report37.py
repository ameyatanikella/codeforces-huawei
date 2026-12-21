"""At each deadline compare complete candidates with the full-budget algorithm."""
import sys,math,csv
import collections as co
from pathlib import Path
from statistics import fmean
from cftrial import OUT,RESEARCH,read_panel,sha,meta
from cfbench.effects import interval,measure
arms={'r1':'One rotation run','rc':'One without rotations','r2':'Two equal, mixed','r3':'Two equal, rotations','r9':'Two equal, plain','r6':'72% rotations then 28% plain','r7':'72% plain then 28% rotations','r8':'Three equal, mixed','r4':'Four equal, mixed','r5':'Ten equal, mixed'}
def audit(file):
 w=iter(file.read_bytes().split())
 n,ctx,B=int(next(w)),int(next(w)),int(next(w))
 a=[(float(next(w)),int(next(w)),int(next(w)),int(next(w))) for _ in range(n)]
 g=[next(w)for _ in range(n*n)];e=[next(w)for _ in range(n*n)]
 edges=[(int(next(w))-1,int(next(w))-1)for j in range(int(next(w)))]
 windows=[(int(next(w)),int(next(w)))for j in range(n)]
 assert next(w,None) is None
 q=math.fsum(x[0]for x in a)
 def score(p):
  assert sorted(p)==list(range(n))
  pos=[None]*n
  o,c=0,0
  links=[i*n+j for i,j in zip(p,p[1:])]
  for t,v in enumerate(p,1):
   pos[v]=t
   assert windows[v][0]<=t<=windows[v][1]
   _,k,y,z=a[v];o+=k;c+=z*k+y*ctx
  # Charge each old output to every later job, right to left.
  pin=0
  for v in reversed(p):
   _,k,y,z=a[v];c+=k*pin;pin+=y
  assert c<=B and all(pos[i]<pos[j]for i,j in edges)
  return 100*(q+math.fsum(float(g[k])for k in links))/(q+100*(n-1))*math.exp(-c/B-.002*math.fsum(float(e[k])for k in links))
 return score
def do(tag):
 plan,jobs=read_panel(tag);p=OUT/'runs'/tag;dst=RESEARCH/'results/v37'
 index=co.defaultdict(dict)
 for r in jobs:index[r['file']][r['arm']]=r
 outcomes=[]; checks=0
 for k,group in sorted(index.items()):
  file=OUT/'cases'/tag/(k+'.in')
  assert {a['input_sha']for a in group.values()}=={sha(file)}
  score=audit(file)
  base=group['v36d']; profile=base['profile']
  for z in arms:
   r=group[z];f=p/(k+'_'+z+'.err')
   assert sha(f)==r['log_sha']
   trial=[];calls=0
   for line in f.read_text().splitlines():
    if not line.startswith('ENTRY '):continue
    _,j,mode,start,end,x,cc,*order=line.split()
    assert int(j)==len(trial)
    val=score([int(i)-1 for i in order])
    assert abs(float(x)-val)<1.1e-9
    calls=int(cc)
    trial.append(val);checks+=1
   if r['status']=='OK':
    assert trial and abs(max(trial)-float(r['points']))<1.1e-9
   ref=float(base['points']);v=float(r['points'])
   outcomes.append(dict(arm=z,file=k,profile=profile,sibling=r['sibling'],n=len(trial),ref=ref,output=v,first=trial[0] if trial else 0,mean=fmean(trial)if trial else 0,last=trial[-1]if trial else 0,
    improved=int(bool(trial)and v>trial[0]+1e-8),calls=calls,work=meta(tag,group['watchearlier']).get('LOOP',[0]*4)[3],status=r['status']))
 def emit(name,rows):
  with (dst/name).open('w',newline='')as f:
   w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
 emit(tag+'_cases.csv',outcomes)
 lines=['# Sharing construction across complete searches','',
  'The [historical maximum](hindsight.md) picks after knowing the score of every full run. Here each candidate reads the input, constructs a legal starting order and builds the price and preference arrays once. All of its searches together get the ordinary single-run budget. Each resets search state and fills its own history before the local optimizers run. Only a whole feasible order can replace the record. The two strategies enable or disable v36d’s double rotation. The remaining code is shared.','',
  f'The replay checked {checks:,} individual orders for legality and recomputed their token cost from suffix prices. The maximum score in each group agreed with the solver output for every successful launch. Scores use the same {len(index)} inputs. The primary reference is the exact v36d source with the same simulated clock. Intervals resample the 25 profiles with all draws kept together. Differences are expressed per 25. A failed run contributes zero.','',
  '| Setting | vs v36d | 95% interval | vs one rotation run | Mean search vs v36d | Best minus mean | Later wins | Repair work | Failures |',
  '|---|---:|---:|---:|---:|---:|---:|---:|---:|']
 data=[]
 for z,title in arms.items():
  subset=[r for r in outcomes if r['arm']==z]
  eff=lambda key:25*fmean(a[key] for a in subset)
  eligible=[r for r in subset if r['work']>0 and r['calls']>0]
  ratio=math.exp(fmean(math.log(t['calls']/t['work']) for t in eligible)) if eligible else 0
  run=measure([(tag,plan,jobs)],z,'v36d')[0]
  d=run['per25']['delta'];lo,hi=run['profile_bootstrap95']
  m=eff('mean')-eff('ref');saved=eff('output')-eff('mean')
  vs=eff('output')-25*fmean(a['output']for a in outcomes if a['arm']=='r1')
  assert abs(m+saved-d)<1.e-8
  nz=sum(a['improved']for a in subset)
  fails=sum(a['status']!='OK'for a in subset)
  data.append(dict(arm=z,setting=title,delta=d,lo=lo,hi=hi,vs_r1=vs,average=m,selection=saved,later_wins=nz,ratio=ratio,failed=fails))
  lines.append(f'| {title} | {d:+.4f} | {lo:+.4f} to {hi:+.4f} | {vs:+.4f} | {m:+.4f} | {saved:+.4f} | {nz} | {ratio:.2%} | {fails} |')
 oracle=25*fmean(max(float(g[x]['points'])for x in ['r1','rc'])-float(g['v36d']['points']) for g in index.values())
 lines+=['',f'If the two single-search controls each had a full budget and an oracle could pick between them, their observed total would change by {oracle:+.4f} per 25 against v36d. This estimate spends two budgets. In a shared budget, later wins count instances in which a later search beat the first complete result. The mean-search column averages all the individual results before picking a winner. The next column measures what selection recovers. The sum gives the actual change. Repair work compares total chain calls against the instrumented v36d with the same time guard, using the geometric mean on active inputs.','',
 '[Full run results]('+tag+'_primary.md) · [By case]('+tag+'_cases.csv) · [Reproduce](../../experiments/v36/racepanel37.sh)']
 emit(tag+'_summary.csv',data)
 (dst/(tag+'.md')).write_text('\n'.join(lines)+'\n')
 print('\n'.join(lines[7:-3]))
if __name__=='__main__':do(sys.argv[1])
