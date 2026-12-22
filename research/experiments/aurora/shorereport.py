from pathlib import Path
import csv,statistics as st,hashlib
from decimal import Decimal as D
d=Path(__file__).parent
def read(k):
 return list(csv.DictReader((d/(k+'.csv')).open()))
def protocol():
 a,b=map(read,('402751221','402745480'))
 assert len(a)==len(b)==25
 v=Path('versions/compact/gemini402751221.cpp')
 assert hashlib.sha256(v.read_bytes()).hexdigest()=='9396edeb2ce7a476ec477e5cfe34f79292a0d6733e178b3a40592439c1c4b90e'
 with (d/'attached_vs_compass.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow('test attached compass raw_delta display_delta'.split())
  x,y=[[D(r['points'])for r in src]for src in (a,b)]
  for i,(k,l)in enumerate(zip(x,y)):w.writerow([i+1,k,l,k-l,round(k,3)-round(l,3)])
  w.writerow(['total',sum(x),sum(y),sum(x)-sum(y),sum(round(k,3)-round(l,3) for k,l in zip(x,y))])
def rows(k):
 keys=['delta25','delta_worst25','lo95','hi95']
 for t in read(k):
  a,b,c,h=[float(t[x])for x in keys]
  n=sum(float(t[str(x)])>0 for x in [12345,87643,236639,731509])
  yield f"{t['variant']:<5} {t['reference']:<8} {t['expt']:<19}  {a:+.3f}  {b:+.3f}   {c:+.3f} to {h:+.3f}   {n}/4"
def report():
 protocol()
 times=[]
 for k in ['leveltest','gem_A','verifygate','gem_B','coasts','tidal']:
  vals=[float(x['time'])for x in read(k)]
  times.append(f'{k:<11} {st.median(vals):.2f} s')
 score='\n'.join(rows('gem_evidence'))
 price='\n'.join(rows('coast_evidence'))
 test='\n'.join(rows('tidal_evidence'))
 result=f"""New pricing comparisons
-----------------------
The supplied file is identical to submission 402751221. SHA-256 verified.
The judge displayed 913.027 to Compass's 913.026. Raw totals in
attached_vs_compass.csv are 913.0267871537 and 913.0275369376.
The attachment won 13 tests. The rounding difference is too small
to distinguish the searches.

Gem is the attachment, tip is Forktip. Reef uses the attachment's
extra edge-price sweeps and its displacement bill when choosing Band
arcs. It refreshes prices when the prefix archive opens. Cove refreshes
at that same point. It excludes the current match while estimating the
best alternatives on either side and repeats that calculation at route
reversal. Neither variant uses test identities or fits solver constants.

These comparisons use four seeds and 1.7 s process CPU. The Mac version
of the attachment substitutes Summit's portable includes and uses the
same explicit time override as all other diagnostic builds. Earlier
controls ran in separate batches on these inputs. Median wall seconds
per run including scheduling delay were

{chr(10).join(times)}

The first 50 inputs use shifted profiles. The next 50 use the original
profiles. The difference in host loads makes these screens exploratory.

Arm   Control  Batch                  Mean    Worst    Approx. 95%         Seeds
{score}
{price}

The fresh tidal panel interleaves all five solvers on 50 cases. One
original sibling and one shifted sibling per family use previously
unseen seeds. The final two rows pool earlier screens with this panel.
The absolute totals in matched_scores.csv are for comparison on the
synthetic distribution. They do not forecast a Codeforces score.

Arm   Control  Batch                  Mean    Worst    Approx. 95%         Seeds
{test}

Cove led mean and worst-seed outcomes in this fresh panel. Against
the attachment its gain was +0.183 on original profiles and -0.004 on
shifted profiles. On the combined panel all four seed averages were
positive. The 95% family interval includes zero. There were 25 case
wins, 16 losses and nine ties in the four-seed case averages. Reef
lost to Compass on the fresh panel and was not advanced.

Early rejection in repair chains
---------------------------------
The failed-rotation cache with an early cost check gained 0.158 on
dev50 but lost 0.119 against Forktip on levelfresh50. The check alone
gained 0.062 in that second test but lost 0.052 on verify50, with three
of four seed means negative. See level_evidence.csv and gate_evidence.csv.
Both variants were excluded.
"""
 if (d/'gemcount_trellis.csv').exists():
  r=read('gemcount_trellis')
  active=[int(a['peak'])for a in r if int(a['peak'])]
  exceed=sum(int(a['layers_above_12288'])for a in r)
  result+=f"""
An instrumented copy of the attachment exercised Trellis on {len(active)}
of {len(r)} runs. Peak layer occupancy was {max(active):,} of 20,480 slots.
The original 12,288 slots were exceeded on {exceed} layers in total.
"""
 for k in ['gem','reef','cove']:
  q=next((r for r in read('audit')if r['tag']==k+'guard'),None)
  if q:
   result+=f"""
{k.capitalize()} completed {q['runs']} tightened-budget runs at ROUTE_TL=4.0 with
{q['invalid']} invalid outputs. The maximum elapsed time was {float(q['max_wall_seconds']):.3f} s.
See {k}_limits.csv for the separate per-threshold comparisons.
"""
 return result
if __name__=='__main__':print(report())
