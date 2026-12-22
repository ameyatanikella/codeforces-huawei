"""Create the user-facing evidence for the exact file published as v37b."""
from pathlib import Path
from decimal import Decimal
import csv,json,re
from verified37 import sources
from cftrial import RESEARCH,OUT,sha
from cfbench.effects import measure,read_panel
from matched37 import record
root=RESEARCH.parent; V=RESEARCH/'experiments/v37'; R=RESEARCH/'results'; panel=R/'v37'
def prepare():
 lock=json.loads((V/'v37b.lock.json').read_text());arm=lock['arm']
 info,src,compact=sources(arm)
 assert arm in ['stride37','equator37','together37']
 from archive37 import source_pair
 status,working=source_pair('v37b')
 assert sha(compact)==lock['sha256']==sha(V/'release/v37b.cpp')
 assert sha(RESEARCH/'sources/former_names/solver_v37b.cpp')==lock['published_source']
 assert sha(root/'versions/compact/v36d.cpp')==lock['parent_sha256']
 rows=list(csv.DictReader((panel/'shortlist.csv').open()))
 pick=json.loads((panel/'shortlist.json').read_text());tag='maps37dual'
 desc=dict(equator37='The solver computes the least loss in a one-to-one assignment when a directed link is required. It scores the remaining network by alternating shortest paths. These estimates change the initial choices and their order during the search.',
 stride37='The solver estimates competitive adjacencies and positions by propagating probability forward and backward across every slot. Each round reprices jobs by the expected number of visits. Only the proposal rankings use the estimates.',
 together37='The solver finds the least possible loss in a relaxed one-to-one assignment when a link is required. It blends this loss into a second model that propagates probabilities forward and backward through every slot. It uses the resulting position and link scores to rank candidate moves.')[arm]
 text=['# v37b Codeforces test build','',
 '[Frozen compact file](../experiments/v37/release/v37b.cpp) · [Readable C++](../sources/former_names/solver_v37b.cpp) · [Change from v36d](../experiments/v37/v37b_vs_v36d.diff) · [Hashes](../experiments/v37/v37b.lock.json)','',
 desc+' It retains v36d’s feasibility checks, one main walk, history optimization and final legal-route comparison. It uses the v37 wall guard of 4.80 seconds and 4.75 seconds of process CPU.','',
 f'The frozen candidate was {arm}. The primary baseline is the submitted v36d. The [selection plan](../experiments/v37/maptest.md) gives each of 50 modeled inputs and 25 fixed cases the same weight. These local results are exploratory. The target of 915 is 2.27636 above v36d’s best reported run. Only the user submits.','',
 '## Selection','',
 '| Frozen build | Modeled vs v36d | Full time vs v36d | Weighted difference | Invalid outputs |',
 '|---|---:|---:|---:|---:|']
 if status=='space':
  text[4:4]=['The [working copy](../../versions/compact/v37b.cpp) has one additional space between double and elapsed in the non-Windows timer declaration. Its SHA-256 is `'+working+'`. The source tokens are unchanged. All local scores use the archived file. The judge reports identify the version by submission order and do not contain a source hash.','']
 elif status=='different':
  text[4:4]=['The working copy now differs from this release. Local scores use the frozen compact file linked above.','']
 judge=R/'v37b/judge_summary.csv'
 if judge.is_file():
  vals=[x for x in csv.DictReader(judge.open()) if x['baseline']=='v36d']
  notes=['## Official results reported by the user','',
     '| Compiler | v37b | v36d | Difference | Gap to 915 | W/L/T | Peak time | Peak MB |',
     '|---|---:|---:|---:|---:|---:|---:|---:|']
  for x in vals:
   name=x['compiler']
   notes.append(f"| {'Mean' if name=='mean'else 'G++'+name} | {Decimal(x['score']):.10f} | {Decimal(x['control']):.10f} | {Decimal(x['delta']):+.5f} | {Decimal(x['gap']):.5f} | {x['wlt']} | {str(int(float(x['max_ms'])))+' ms' if x['max_ms'] else '—'} | {int(float(x['max_mb'])) if x['max_mb'] else '—'} |")
  if len(vals)==3:
   notes+=['','All 50 cases passed. The mean change per 25 was +0.11283 with a 95% paired interval of −0.24861 to +0.53089. Average both compiler differences inside each case and then resample the 25 cases. The spread allows both a loss and a gain. The best single run remains v36d on G++20.','',
      'Case 23 gained 0.41785 with G++23 and lost 0.13154 with G++20. It accounts for 0.54940 of the 0.83862 difference between the two compiler comparisons. Case 10 lost on both compilers. Omitting cases 10 and 23 leaves +0.05000 across the other 23 cases. Cases 1, 4, 5, 6, 8, 11 and 13 improved on both compilers. Cases 10, 14, 22 and 24 declined on both. These comparisons are descriptive.','',
      'Compared with v37 the average change was +0.03060. Against v27b it was +0.78299. The two new runs did not establish an improvement over v36d.']
  notes+=['','[G++20 input](../experiments/v37/posted37bg20.raw) · [G++23 input](../experiments/v37/posted37bg23.raw) · [Paired summaries](v37b/judge_summary.csv) · [Case details](v37b/judge_by_case.csv)','']
  text[text.index('## Selection'):text.index('## Selection')]=notes
 for name,delta in sorted(pick['effects'].items(),key=lambda r:-r[1]):
  group=[r for r in rows if r['arm']==name and r['ref']=='v36d']
  assert len(group)==2
  label='**'+name+'**' if name==arm else name
  text.append(f"| {label} | {float(group[0]['delta']):+.4f} | {float(group[1]['delta']):+.4f} | {delta:+.4f} | {sum(int(r['fails'])for r in group)} |")
 text+=['','All differences are per 25 cases. Scores are matched on identical inputs. Non-OK outputs count as zero. Quality, token cost, risk and failures divide the score difference using the logarithmic mean. Positive components favor v37b. The intervals resample the 25 families and are unadjusted for choosing a build.','',
 '| Test | Reference | Points | Difference | 95% interval | W/L/T | Quality | Tokens | Risk | Failures |',
 '|---|---|---:|---:|---:|---:|---:|---:|---:|---:|']
 def row(z,n):
  p=z['per25'];lo,hi=z['profile_bootstrap95'];wlt='/'.join(map(str,z['WLT']))
  return f"| {n} | {z['baseline']} | {p['points']:.4f} | {p['delta']:+.4f} | {lo:+.4f} to {hi:+.4f} | {wlt} | {p['gain']:+.4f} | {p['cost']:+.4f} | {p['risk']:+.4f} | {p['failure']:+.4f} |"
 fresh=[]
 if record('confirm37b').exists():
  m=json.loads(record('confirm37b').read_text());assert m['methods'][-1]in (arm,'v37b')
  for x in m['panels']:
   if (OUT/'runs'/x['tag']/'checksums.json').exists():fresh.append((x['tag'],*read_panel(x['tag'])))
 for base in ['v36d','v27b']:
  for tag,title in [('maps37first','Modeled 50'),('maps37shh','Full time 25')]:
   z,_=measure([(tag,*read_panel(tag))],arm,base);text.append(row(z,title))
  if fresh:
   z,_=measure(fresh,m['methods'][-1],base);text.append(row(z,'Fresh '+str(z['n'])))
   for opt,desc in [('stress','Reduced CPU'),('shh','Full time repeat')]:
    t=m[opt]['tag']
    if (OUT/'runs'/t/'checksums.json').is_file():
     q,_=measure([(t,*read_panel(t))],m['methods'][-1],base)
     text.append(row(q,desc+' '+str(q['n'])))
 use=[r for r in rows if r['ref']=='v36d'and r['arm']==arm and r['tag']=='maps37shh'][0]
 text+=['','## Submission checks','',f"- LF size {info['bytes']:,} bytes, {info['lines']} line feeds. CRLF size {info['crlf']:,} bytes against a 65,536-byte limit.",
 f"- The full-time run peaked at {float(use['wall']):.3f} seconds and {float(use['rss']):.2f} MiB according to the local benchmark. [All three candidates and controls](v37/shortlist.csv)."]
 a=(V/(arm+'_proof.log')).read_text();assert 'Exact on 120 small cases' in a and 'Panel candidate passed' in a
 log=(V/(arm+'_peak.log')).read_text();peak=int(re.search(r'(\d+)\s+maximum resident set size',log)[1])/2**20
 tm=float(re.search(r'([0-9.]+) real',log)[1])
 text+=[f"- On 497 agents, the standalone time -l check used {tm:.2f} seconds and {peak:.2f} MiB. [Measurements](../experiments/v37/{arm}_peak.log).",f"- Native C++20 and C++23 compact builds and the readable C++20 build matched on the two public examples and 120 small exact tests. [Build and route checks](../experiments/v37/{arm}_proof.log)."]
 tag='maps37dual';q=OUT/'reports'/tag/'summary.json'
 if q.exists():
  assert not json.loads(q.read_text())['failures']
  for c in ('20','23'):
   p=OUT/('gnu'+c)/'runs'/tag
   cfg=json.loads((p/'plan.json').read_text())
   assert cfg['mode']=='release' and [z['source_sha']for z in cfg['arms']if z['name']==arm]==[info['sha256']]
   assert [v['status']for v in csv.DictReader((p/'scores.csv').open())if v['arm']==arm]==['OK','OK']
  text+=['- Both public examples passed on Linux x86-64 GCC 13.2 in C++20 mode and GCC 14.2 in C++23 mode. [Compiler log](../experiments/v37/maps37dual.log).']
 text+=['',f"SHA-256 `{info['sha256']}`.",'', '[Published methods and adaptation tests](../experiments/v37/literature.md) · [Goal and data](v37/headroom.md) · [Other search experiments](v37/exploration.md)']
 (R/'analyses/v37b_analysis.md').write_text('\n'.join(text)+'\n')
 print('\n'.join(t for t in text if t.startswith('| ')and'v36d |'in t))
if __name__=='__main__':prepare()
