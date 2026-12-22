"""Trace the selected exploratory implementation through the user trial and compact tests."""
import csv,re,json
from decimal import Decimal as D
from archive37 import source_pair,V,ROOT
from cftrial import OUT,RESEARCH,sha,read_panel
from cfbench.effects import measure
A=RESEARCH/'results'
C=A/'v37c'
C.mkdir(exist_ok=True)
def brief():
 status,current=source_pair('v37c')
 lock=json.loads((V/'v37c.lock.json').read_text())
 assert sha(RESEARCH/'sources/former_names/solver_v37c.cpp')==lock['published_source']
 digest=lock['sha256']
 assert sha(ROOT/'versions/compact/v36d.cpp')==lock['parent_sha256']
 text=['# v37c, simultaneous link changes','',
    '[Frozen C++ for the trial](../experiments/v37/release/v37c.cpp) · [Readable source](../sources/former_names/solver_v37c.cpp) · [Changes from v36d](../experiments/v37/v37c_vs_v36d.diff) · [Screen instrumentation](../experiments/v37/v37c_counters.diff)','',
    'Start with the [v36d release](../../versions/compact/v36d.cpp). Pick a weak or random link, then search a small set of possible new connections in either direction. Reassign 3, 5, 7, 9, 11, 13 or 15 heads at once. Follow the resulting runs and require one connected path. Test the complete token bill, risk, gain, precedence and positional charges before changing the current route. The original solver still checks the final legal order. The [proof and ten-agent example](../experiments/v37/reroute.md) explain the reach of the change.','',
    f'The frozen source occupies {lock["bytes"]:,} bytes, or {lock["crlf"]:,} with CRLF. SHA-256 `{digest}`.']
 if status!='identical':
  text+=['',f'The [working copy](../../versions/compact/v37c.cpp) differs from the archived file. The current SHA-256 is `{current}`. The comparisons use the original archive.']
 text+=['','## Official comparison','']
 if (C/'judge_summary.csv').exists():
  rows=list(csv.DictReader((C/'judge_summary.csv').open()))
  text+=['| Run | v37c | v36d | Difference | Gap to 915 | W/L/T | Time | Memory |','|---|---:|---:|---:|---:|---:|---:|---:|']
  for x in rows:
   if x['baseline']!='v36d':continue
   c=x['compiler'];name='G++'+c if c!='mean'else'Mean'
   t='—'if not x['max_ms']else str(int(float(x['max_ms'])))+' ms'
   m='—'if not x['max_mb']else str(int(float(x['max_mb'])))+' MB'
   text.append(f"| {name} | {D(x['score']):.10f} | {D(x['control']):.10f} | {D(x['delta']):+.5f} | {D(x['gap']):.5f} | {x['wlt']} | {t} | {m} |")
  for x in rows:
   if x['baseline']=='v36d'and x['compiler']=='mean':
    text+=['',f"Average the compiler changes within a case, then resample the 25 paired cases. The 95% interval for the change from v36d runs from {D(x['lo']):+.5f} to {D(x['hi']):+.5f}. Cases 10 and 23 accounted for {D(x['case10']):+.5f} and {D(x['case23']):+.5f} respectively. The remaining 23 cases contributed {D(x['others']):+.5f} together."]
  for x in rows:
   if x['baseline']=='v37b' and x['compiler']=='mean':
    text+=['',f"The compiler average changed by {D(x['delta']):+.5f} against v37b. The stronger v37c run was 0.10792 below the highest v36d total. Taking the better observed score separately on each case across both v37c runs gives 912.7683467365. [Hindsight comparison](v37/hindsight.md)."]
  text+=['','[Official totals](v37c/judge_summary.csv) · [Per-case results](v37c/judge_by_case.csv)']
 else:
  text+=['The user requested the candidate for testing after the initial screen. No judge result has been recorded for this version yet.']
 text+=['','## Local paired scores','',
   'The k3 screen uses the instrumented source selected on the same inputs. The published source omits the counters and logging. Later compact rows use the frozen source with either the simulated judge clock or the unmodified local timer. No local score is treated as an official result. All failures count as zero. Scores are normalized to 25. Intervals resample 25 profiles.','',
   '| Study | Reference | Inputs | Score | Difference | 95% interval | W/L/T | Gain | Cost | Risk | Failures |','|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|']
 specs=[('reroute37','k3','Screen'),('crown37first','crown37','Fresh simulation'),('crown37shh','crown37','Full time')]
 artifacts=[]
 for tag,arm,name in specs:
  if not (OUT/'runs'/tag/'checksums.json').exists():continue
  plan,jobs=read_panel(tag);q=lock['initial_screen']['instrumented_source']if arm=='k3'else digest
  ids={a['name']:a['source_sha'] for a in plan['arms']}
  assert ids[arm]==q and ids['v36d']==lock['parent_sha256']
  select=[j for j in jobs if j['arm']==arm]
  for ctrl in ['v36d','v37b','v27b']:
   if ctrl not in ids:continue
   z,_=measure([(tag,plan,jobs)],arm,ctrl)
   p=z['per25'];lo,hi=z['profile_bootstrap95'];wlt='/'.join(map(str,z['WLT']))
   text+=['| {} | {} | {} | {:.4f} | {:+.4f} | {:+.4f} to {:+.4f} | {} | {:+.4f} | {:+.4f} | {:+.4f} | {} |'.format(name,ctrl,z['n'],p['points'],p['delta'],lo,hi,wlt,p['gain'],p['cost'],p['risk'],z['status_failures'])]
   artifacts.append(dict(tag=tag,candidate=arm,control_name=ctrl,n=z['n'],low=lo,high=hi,wlt=wlt,failed=z['status_failures'],worst_seconds=max(float(t['time'])for t in select),peak_mib=max(float(t['rss'])for t in select),**p))
 with (C/'trials.csv').open('w',newline='')as f:
  w=csv.DictWriter(f,list(artifacts[0]));w.writeheader();w.writerows(artifacts)
 text+=['','[Numerical record](v37c/trials.csv) · [All tested settings](v37/reroute37_primary.md)','',
    'The initial screen gained 0.28967 per 25 on 50 modeled inputs. The setting was selected from eleven active choices. Its adjusted sign test gave p = 0.260. This is a tentative lead. The primary repair routine received 98.19% of the control’s calls. On the instrumented test, 1,386 accepted rewirings changed three links, and 382 changed five or more. Only one changed fifteen. Removing all three-link proposals made outcomes worse in the matched setting.','',
    '## Checks','',
    '- The [independent reconstruction test](../experiments/v37/checkreroute.log) compared 76,320 exchanges, including 68,360 disconnected proposals, and 2,000 larger searches. Both optimized and sanitizer runs passed.']
 for file in ['crown37_proof.log','crown37_second.log']:
  q=V/file
  if q.exists()and q.read_text().endswith('Panel candidate passed\n'):
   text+=['- Compact C++20, compact C++23 and readable C++20 matched exact optima and returned identical output in 120 tiny cases. Both public examples passed. [Log](../experiments/v37/'+file+').']
   break
 p=V/'crown37_release.log'
 if p.exists() and 'Release validation passed' in p.read_text():
  log=(V/'crown37_peak.log').read_text()
  tm=D(re.search(r'([0-9.]+) real',log)[1]);mem=int(re.search(r'(\d+)\s+maximum resident',log)[1])/2**20
  text+=[f'- A separate 497-agent test took {tm:.2f} seconds and {mem:.2f} MiB peak RSS. [Peak memory](../experiments/v37/crown37_peak.log).']
 if (OUT/'reports/crown37dual/summary.json').exists():
  assert not json.loads((OUT/'reports/crown37dual/summary.json').read_text())['failures']
  for mode in ('gnu20','gnu23'):
   path=OUT/mode/'runs/crown37dual'
   t=json.loads((path/'plan.json').read_text())
   assert [j['source_sha']for j in t['arms']if j['name']=='crown37']==[digest]
   assert [j['status']for j in csv.DictReader((path/'scores.csv').open())if j['arm']=='crown37']==['OK','OK']
  text+=['- Linux x86-64 GCC 13.2 and 14.2 both passed the two public examples. [GNU log](../experiments/v37/crown37dual.log).']
 (A/'analyses/v37c_analysis.md').write_text('\n'.join(text)+'\n')
 print('\n'.join(t for t in text if ' | v36d |' in t))
if __name__=='__main__':brief()
