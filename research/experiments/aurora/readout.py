"""Make the notes and confirmatory comparisons from the immutable score tables."""
import statistics as st,csv,math,os
from pathlib import Path
from four import seeds
from compare_seeds import rows,report
d=Path(__file__).parent
def load(name):return list(csv.DictReader((d/(name+'.csv')).open()))
def judge(sid):
 r=load(sid)
 assert len(r)==25
 from decimal import Decimal
 return '%s   %s   %.3f   %4d ms   %2d MB'%(r[0]['version'].replace('gemini402751221','gemini').ljust(13),sid,sum(round(Decimal(v['points']),3)for v in r),max(int(v['time_ms'])for v in r),max(int(v['mem_mb'])for v in r))
from shorereport import report as shores_report
from temporeport import report as timing_report
from portreport import report as port_report
from locked_stats import report as locked_report
def main():
 experiments=[
 ('test50','compass',['summit','repeat']),('holdout','compass',['summit','repeat']),
 ('test50','panels',['summit','repeat']),('holdout','panels',['summit','repeat']),
 ('cross50','tandem',['summit','repeat']),('transfer50','tandem',['summit','repeat']),
 ('varied','rapid',['summit','repeat']),('transfer50','rapid',['summit','repeat']),
 ('sailtest','sail',['summit','repeat']),('sailtest','sail',['compass'])]
 summary=[]
 with (d/'confirmation.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow(['candidate','test','control','mean_delta25','worst_seed_delta25',*seeds,'se_25families','approx_95_lo','approx_95_hi','wins','losses'])
  for tag,k,ref in experiments:
   v,t,mu,low,*a=report(k,[(tag,ref)])
   control='Summit x2' if len(ref)>1 else 'Compass'
   w.writerow([k,t,control,mu,low,*a])
   summary.append(f'{k:<9} {t:<11} {control:<10} {mu:+.3f}   {low:+.3f}    {a[5]:+.3f} to {a[6]:+.3f}     {sum(i>0 for i in a[:4])}/4')
 audits=load('audit')
 total=sum(int(r['runs'])for r in audits);bad=sum(int(r['invalid'])for r in audits)
 off=[judge(x.stem)for x in sorted(d.glob('4????????.csv'))]
 more=[]
 for r in load('meridian_evidence'):
  suite={'meridianA_paired':'reserve 50','meridianB_paired':'fresh 50'}.get(r['expt'],'combined 100')
  ctr='Summit x2' if 'summit' in r['reference'] else 'Compass'
  data=[float(r[key])for key in ['delta25','delta_worst25','lo95','hi95']]
  positive=sum(float(r[str(i)])>0 for i in seeds)
  more.append(f'{suite:<13} {ctr:<10} {data[0]:+.3f}   {data[1]:+.3f}    {data[2]:+.3f} to {data[3]:+.3f}     {positive}/4')
 cut=next(r for r in audits if r['tag']=='meridian_guard')
 skips=sum(int(v['cost'])<0 for key in ('reach50','meridianA','meridianB') for v in load(key))
 timers=[]
 for r in load('clock_evidence'):
  label={'timedelay':'dev50','clocktest':'blind50'}.get(r['expt'],'combined')
  a=[float(r[key])for key in ['delta25','delta_worst25','lo95','hi95']]
  wins=sum(float(r[str(i)])>0 for i in seeds)
  timers.append(f'{label:<13} {a[0]:+.3f}   {a[1]:+.3f}    {a[2]:+.3f} to {a[3]:+.3f}     {wins}/4')
 watch=next(r for r in audits if r['tag']=='sundialguard')
 caprows=load('prospect_evidence')
 verify=[]
 for r in caprows:
  ctr=r['reference'].replace('summit+repeat','Summit x2').capitalize().replace('Summit x2','Summit x2')
  labs='shifted 50'if r['expt']=='prospect'else'combined 150'
  a=[float(r[key])for key in ['delta25','delta_worst25','lo95','hi95']]
  wins=sum(float(r[str(i)])>0 for i in seeds)
  verify.append(f'{labs:<13} {ctr:<10} {a[0]:+.3f}   {a[1]:+.3f}    {a[2]:+.3f} to {a[3]:+.3f}     {wins}/4')
 guard=next(r for r in audits if r['tag']=='capstanguard')
 slow=load('halfclock_details')
 assert len(slow)==112 and all(int(r[k])>0 for k in ['mirror','trellis','post_trellis_available','band','polish']for r in slow)
 splitrows=load('fork_evidence')
 rollback=load('rollbacks')
 counters={k:sum(int(v[k])for v in rollback)for k in ['attempts','accepted','undo_checks','success_checks']}
 forkguard=next(r for r in audits if r['tag']=='forkguard')
 branches=[]
 for r in splitrows:
  name={'splits':'development','forkfresh':'fresh'}.get(r['expt'],'combined')
  ctr=r['reference'].replace('summit+repeat','Summit x2').capitalize()
  h=[float(r[k])for k in ['delta25','delta_worst25','lo95','hi95']]
  nw=sum(float(r[str(i)])>0 for i in seeds)
  branches.append(f'{name:<13} {ctr:<10} {h[0]:+.3f}   {h[1]:+.3f}    {h[2]:+.3f} to {h[3]:+.3f}     {nw}/4')
 pooled=load('combined_tip')[0]
 text=f"""Routing search validation                 2026-12-18
======================================================

Official scores
---------------
Version         Submission  Points    Time      Memory
{chr(10).join(off)}

{locked_report()}
{port_report()}
{timing_report()}{shores_report()}
Summit scored 913.007 on submission 402741717. Displayed scores add the
rounded per-test values. Time and memory are the largest per-test values.

Development and confirmation evidence
-------------------------------------
Comparison tables use the equivalent of a 25-case total. Positive favors
the candidate. The last column counts seeds with positive mean differences.

Candidate Suite       Control    Mean     Worst     Approx. 95% interval  Seeds
{chr(10).join(summary)}

Worst takes each solver's minimum across four seeds on each case, then
averages the paired differences. Each case has equal weight. Summit x2
uses the average of two independent runs of Summit for every case and
seed. The approximate intervals treat the 25 synthetic family averages
as independent and use a t multiplier of 2.064. They do not account for
selection among experiments or error in the generator assumptions.

The reserve Sail comparison shows a positive mean against Compass on each
seed. Its interval still includes zero. A small preliminary lead alone
does not establish an advantage on the unseen final cases.

Meridian 2 and the return to Compass
------------------------------------
Meridian 2 keeps Compass's schedule and weights. It inverts the short
and long history of successors at each reversal and rejects impossible
window shifts early. The packer checked token equivalence. The name in
the experiment tables is meridian. The release uses meridian2.cpp to
preserve an unrelated older source file.

Suite         Control    Mean     Worst     Approx. 95% interval  Seeds
{chr(10).join(more)}

The reserve comparison used prior controls at the same CPU budget.
The fresh batch used 50 new inputs created after freezing the candidate,
with all six arms interleaved. Both used 1.7 seconds of process CPU per
solver and four seeds. The combined results reuse the screening set.
meridian_evidence.csv includes per-seed results and the range of totals
after leaving out one family at a time. meridian_limits.csv compares both
sides of the thresholds to earlier Summit runs on the same inputs.

The release passed {int(cut['runs'])-int(cut['invalid'])}/{cut['runs']} four-second budget checks.
Peak wall time was {float(cut['max_wall_seconds']):.3f} seconds including startup.
The highest cost used {100*float(cut['max_cost_ratio']):.4f}% of its allowed budget.

stability.csv averages both sets of Compass development timings before
pooling the four original 50-case suites. The overall estimated lift
over Summit is +0.024 with a worst-seed difference of +0.072. In separate
tests using Sail as the base, Harbor considered direct precedence
obstacles and Beacon ranked repair opportunities by foregone value.
Their development results in reach_pair.csv are exploratory.

Scheduling delay experiment
---------------------------
Sundial 2 uses Meridian 2's search. On Windows it targets 4.75 s of CPU
and keeps a backup 5.8 s wall watchdog from older solver builds. The CPU
estimate can only advance. A failed time query falls back to wall time.
The explicit ROUTE_TL override still measures elapsed wall time.

The diagnostic clock used virtual wall time equal to 1.25 times CPU time
with a 1.7 s scaled solver limit. This simulates 20% descheduling. More
CPU time for the new version is the intended effect. These differences
apply to that condition only. The experiment reuses dev50 and blind50.
The average CPU measurements are in clocks.csv.

Suite         Mean     Worst     Approx. 95% interval  Seeds
{chr(10).join(timers)}
The mock Windows release passed {int(watch['runs'])-int(watch['invalid'])}/{watch['runs']} budget checks in wall mode.
Peak wall time was {float(watch['max_wall_seconds']):.3f} seconds including process startup.
The Codeforces timing explanation and Windows clock documentation are at
https://codeforces.com/blog/entry/85677
https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocesstimes

Compass and the same Windows clock
-----------------------------------
Waypoint 2 restores the complete Compass search. The two readable files
are byte identical starting at struct RNG. Against Compass on fresh50 at
20% simulated descheduling, it gained +0.213 on the mean and +0.380 on the
worst-seed metric. Three seeds gained, one lost. The family interval
runs from -0.005 to +0.431. See baseclock_evidence.csv.

With each solver given the same CPU budget, Zenith and Capstan choose
the next repair by accounting for the other available connections.
Zenith uses Compass as a base, Capstan uses Meridian 2. Paired comparisons
on reserve50 and guard50 found mean gains of +0.011 and +0.097 over
Waypoint. The seed counts were 2/4 and 3/4. Both intervals include zero.
The paired experiments are in return_evidence.csv. The Meridian control
in the final row was timed separately, the Waypoint control concurrently.

Capstan confirmation
--------------------
The final draw used 50 new cases from the shifted family model. The code
and seed list were frozen first. All seven arms ran in shuffled order
with equal process CPU limits. The combined row includes the two earlier
screening batches. Details are in prospect_evidence.csv.

Suite         Control    Mean     Worst     Approx. 95% interval  Seeds
{chr(10).join(verify)}

Capstan 2 release checks
-------------------------
The 64,972-byte CRLF submission is versions/compact/capstan2.cpp. The full source
is research/sources/former_names/solver_capstan2.cpp. Only one expression changed in
the search from Sundial 2. It selects the cut whose endpoints have the
highest estimated gain from reconnecting, using the same prices as the
following repair step. All other search weights and timers are unchanged.

The archive includes 56 four-second release runs on tightened budgets.
{guard['invalid']} violations. Peak elapsed process time including startup was
{float(guard['max_wall_seconds']):.3f} s and the highest cost ratio was {100*float(guard['max_cost_ratio']):.4f}%.
On two native runs with a mock Windows clock and default limits, the
largest observed wall time was 4.69 s and peak RSS was 47,792,128 bytes.
The static GNU 14.2 smoke test and 50 native release samples passed.

The half-speed diagnostic advances the wall clock twice as fast with
ROUTE_TL at four seconds. In 112/112 tests of Capstan and Compass the
instrumented solvers had time for the post-anneal Trellis pass, entered
Band and entered polish. All final outputs verified. This checks stage
entry and feasibility. Individual time-bounded searches may exit early.
See halfclock_details.csv and the separate capstanguard.csv release run.

capstan_limits.csv covers both sides of the size, window, mobility and
density cutoffs. The multiple-instance density panels gained on both
sides of both thresholds. One single-instance panel at M just below 3N
lost 0.0075 points on average with a mean repeat variation of 0.0500.
In response to this variation, a separate 32-case replication used
eight more pairs at each density threshold, four seeds, two Summit
runs and matched v38 and v36d. Capstan improved every side's mean by
0.0004 to 0.0025 points per case. Those differences are smaller than the
corresponding standard errors. See expanded_density in cutoffs.csv.
Small regressions remain possible.

Repair workload and bounded retries
-----------------------------------
Capstan reserved about 5.5 million trial slots per short diagnostic run
on average on the 192 runs with rotations. Some slots were rejected
before expansion. Two speed experiments returned exactly the same routes
as Capstan on 400 deterministic replays each. The CPU check on 200 pairs
found 0.94% less CPU for vectorization and 0.21% more CPU for reusing
penalties and rejecting more infeasible endpoints. Both were excluded.

Forktip follows the highest-ranked repair then tries at most one backup,
starting with the deepest failed expansion. Retrying only at the root
gained +0.016 points and lost on two seeds so it was excluded.
fork_evidence.csv covers matched comparisons and per-seed details.

Suite         Control    Mean     Worst     Approx. 95% interval  Seeds
{chr(10).join(branches)}

The diagnostic logged {counters['attempts']:,} backups with {counters['accepted']:,} successful completions.
It recomputed route state after {counters['undo_checks']:,} rollbacks and {counters['success_checks']:,} successes.
The release had {forkguard['invalid']} invalid results on {forkguard['runs']} tightened budgets at four seconds.
Peak wall time was {float(forkguard['max_wall_seconds']):.3f} s. See tip_limits.csv for threshold pairs.

Earlier paired search comparisons
--------------------------------------------
Forktip and Compass ran in four paired comparisons, blind50, fork50,
levelfresh50 and verify50. The reference in fork50 was Waypoint, which
uses the Compass search. Their default Windows timers differ but the
1.7 s process-time builds bypass both. These tests measure the algorithms
at equal CPU budgets, with 200 distinct cases across 25 modeled families.

Forktip versus Compass, on a 25-case scale
Mean difference     {float(pooled['mean']):+.3f}
Worst-seed metric   {float(pooled['worst']):+.3f}
95% family interval {float(pooled['lo95']):+.3f} to {float(pooled['hi95']):+.3f}
Four seed means     {' '.join(f"{float(pooled[str(i)]):+.3f}" for i in seeds)}
Families won / lost {pooled['wins']} / {pooled['losses']}

See tip_compass.csv and combined_tip.csv. This summary is exploratory.
Some family configurations were also used to screen other methods.

One mock Windows Forktip run under competing load took 5.57 wall
seconds with 4.69 charged CPU seconds. Another took 4.72 wall seconds.
The timing guard permits at most 5.8 s of wall time on Windows when the
default CPU clock works. Explicit ROUTE_TL uses the stricter wall clock.
The 25 official cases peaked at 4,750 ms and 53 MB. The submission fits
in 64,977 bytes with CRLF.

Three other repair variants all trailed Forktip at equal CPU
budgets on blind50. See divergence.csv. The results do not justify
replacing Forktip with a wider search.

Data and controls
-----------------
Codeforces shows the judge results and hides the inputs. The size estimates
and generation parameters come from the workspace's frozen profile model.
The twelve sets use 650 distinct input hashes and distinct generator seeds.
The first eleven sets contain two draws per family. The last contains
four draws per family. The held-out
set also varies sizes and family parameters. The solver RNG seeds are
12345, 87643, 236639 and 731509. No test ID or family index enters the solver.

The test50, test51, cross50 and varied runs used dev50 for development.
The holdout run used blind50, transfer50 used fresh50, and sailtest used
reserve50. These comparisons pair the main candidates with controls run in
the same batch. Each of the latter two runs uses 1.7 seconds of process CPU in
diagnostic builds. On a busy machine those runs can exceed five wall
seconds. The packed releases retain the time guard. Run audit.csv keeps
the clock modes separate.

The outer timeout interrupted {skips} process-CPU measurements during system
contention. The original rows with no output remain in the raw CSVs.
retry_cpu.py required an empty output, an expired harness clock and a
matching binary hash before rerunning those measurements. The tables use
the completed pairs. Release runs use wall time and are never replaced.

dev_profiles.csv records N, M/N, interval width, S and R quantiles, and
bounds on B divided by minimum cost. The bound from below uses a legal
witness. The upper bound uses the cheaper orientation of every job pair
unless a window or DAG path forces the other order. The exact optimum is
unknown for full-size cases.

Safety and search checks
------------------------
{total:,} scored outputs across the main comparisons and stress checks.
{bad} invalid outputs. The local scorer checks permutation, intervals, DAG,
budget and output format.

The budget slice applies cuts of 2% and 5% on seven families, each at
four seeds. The tightest control starts at 1.053 times witness cost to
keep a legal witness after a 5% cut. Sail and Compass each passed 56/56
at ROUTE_TL=4.0. Their largest measured process wall times including
startup were 4.013 and 4.053 seconds. The separate instrumented Panels
run reached Trellis, Band, window search and polish in all 56 runs.
An additional binding example exercises both budget retries at 368/368.

cutoffs.csv contains the simultaneous tests around size, density, mobility
and active-window cutoffs. The smooth Rapid variant is named glidefast in
those rows and Sail in the release. Their readable C++ sources matched
byte for byte. The score changes near a single threshold vary by seed.

Compass synchronizes both directions of the route history, updates
candidate estimates at reversal, retries over-budget solutions, and caps
wide DP layers at 24,000 labels. Sail adds earlier rejection of costly
repair chains, a failed-rotation cache, variable repair breadth and
continuous scheduling based on size, edge density and window mobility.
Panels' local window optimizer matched brute force in 400 small checks.
It improved one of 200 fixed Summit solutions. That sweep and the
experimental crossing moves were left out of Sail and Compass.

Reproduction
------------
Run bash research/experiments/aurora/summarize.sh from the workspace root
to rebuild the comparison tables from the recorded runs. Then run
python3 research/experiments/aurora/readout.py to refresh this report.
The twelve JSON manifests retain the original input generation parameters,
random seeds and hashes. Each bin/stride run folder includes a cmd.txt with
the invoked command and executable hashes. The extra Rapid arm used by
transfer50 is recorded in transfer50.arms. Use a new run name to rerun trials.
"""
 (d/'report.txt').write_text(text)
if __name__=='__main__':main()
