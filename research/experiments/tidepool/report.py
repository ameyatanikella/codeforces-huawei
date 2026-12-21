from pathlib import Path
import csv,json,hashlib,sys,contextlib
from release_table import releases,get
d=Path(__file__).parent
def summarize():
 def read(n):return get(d/(n+'.csv'))
 print('Eddy follow-up for Codeforces 2291A')
 print('====================================\n')
 print('Official preliminary results\n')
 print('Submission  Solver         Points     Peak ms   Peak MB')
 print('402752446   Tempo         913.070       4734        53')
 print('402761932   Eddy          913.029       4718        53')
 for r in read('releases'):
  print(f"{r['submission']}   {r['solver'][:-4].capitalize():12s}  {float(r['display']):7.3f}     {r['max_ms']:>6s}   {r['max_MB']:>7s}")
 print("""
Codeforces displays the sum of the 25 separately rounded scores.
See releases.csv for source hashes and submission links. Individual
scores and runtimes are in CSV files named by submission ID. I left
the choice of final submission to the user.

All candidates derive from the frozen Eddy source in build.py. None
branches on a judge test number or a file fingerprint. I used the
public scores as a check only. I did not change the solver RNG seed
for the judge or optimize numerical weights on preliminary tests.
The 25 judge inputs are hidden. Synthetic results do not predict an
official ranking or establish how a variant will perform in the finals.

Paired results
--------------

Each development panel contains 50 new cases, two per modeled family.
The 25-family generator is research/tools/cfbench/families.py. Its
parameters, input hashes, seeds and witness hashes are in the JSON
manifests. The four solver seeds are 45871, 227791, 376351 and 693413.
Each arm received 1.7 seconds of process CPU per case under Clang.
The order of arms was randomized. All comparisons below use concurrent
controls measured in the same batches. The release builds keep their
original judge timers. Differences use the equivalent 25-case scale.

Model_families.csv describes the first 100 cases used for Spinnaker.
The window widths are fractions of N. Distributions of gains and risks
exclude the diagonal. The interval for budget divided by minimum cost
uses a legal witness and the cheapest verified tested route as upper
bounds on minimum cost. Its lower cost bound adds all fixed charges and
the cheaper orientation of each pair, respecting forced directions.
Statistics in each row average the four siblings of a modeled family.

The Min column compares each solver's worst seed on each instance.
Seed wins count positive averages. Low and High are approximate 95%
intervals across 25 family means before accounting for multiple trials.
A new case set is independent of the earlier draws, but the same model
is used in every set. Small gains and losses are uncertain.
""".replace('Model_families.csv','model_families.csv'))
 print('Solver         Cases     Mean      Min  Seeds      Low     High')
 table=read('cohorts')
 for r in table:
  if r['control']!='eddy':continue
  print(f"{r['solver']:<14s} {50*len(r['panels'].split('+')):5d} {float(r['mean25']):+8.4f} {float(r['minima25']):+8.4f}    {sum(float(r[z])>0 for z in ['45871','227791','376351','693413'])}/4 {float(r['lo']):+8.4f} {float(r['hi']):+8.4f}")
 print('All controls in this table are Eddy. See cohorts.csv for others.')
 if (d/'heldout.csv').is_file():
  print("""
Separate validation
-------------------

The 100 additional inputs in helix100.json come from new generator
seeds. Four draws per family use four solver seeds different from
development. Each solver has 2.0 CPU seconds on the local machine.
The table shows changes relative to Eddy. The averages in this table
are deliberately separate from the 1.7-second development comparisons.

Solver         Mean      Min   102211   337541   604141   838351      Low     High""")
  for r in read("heldout"):
   if r['control']=='eddy':
    print(f"{r['arm']:<11s}",' '.join(f"{float(r[key]):+8.4f}" for key in ['delta25','worst_delta25','102211','337541','604141','838351','lo','hi']))
  print("See heldout.csv for other controls and helix_edges.csv for paired cases.")
 print("""
What changed
------------

Hawser moves an entire sequence where an archived path and the current
path already agree. Spinnaker replaces a redundant proposed connection
with one drawn from the saved paths that offer a different successor.
The sampling table is rebuilt on every save and mirror. Neither the
objective nor the constraints change. See links.py and distinct.py.
Spinnaker gained 0.122 versus Eddy and 0.192 versus Tempo on its first
100 instances. Those numbers include its screening set. The table
includes all later comparisons, even the ones where it lost.

Lapwing reconnects cut endpoints along alternating cycles. Petrel uses
the incumbent as the donor. Gannet jointly reroutes three equal-length
blocks and accounts for the pairwise token interactions. I checked
9,868 accepted alternating exchanges and 993 accepted block cycles
by recomputing the state. These checks found few immediate records.
The alternating code uses the maximum displaced position for interval
reconstruction. The early prototype used the wrong endpoint and was
discarded before the reported tests.

See downloads.txt and inventory.csv for the other local submissions.
The double rankings, exact duplicate detection, Band feedback and two
restarts were tested in discover and relaytest. The separate assignment
probe used 200 fixed Eddy routes. The single-job version never improved
one. Equal-length blocks helped once. See match_summary.csv.

Regatta also checks for unused alternatives in the second proposal
generator. Windlass omits the shared path rule. Galleon samples
distinct destinations uniformly. Telltale, Rigging and Bosun use
archived paths to suggest continuation steps during repair. The
feedback experiments compared immediate success to keeping an arc
over a batch. Those attempts did not clearly improve on Eddy.

Bollard charges the entire new window penalty on eligible failed moves.
Wharf and Pontoon use only the two endpoints. Ketch gives a redundant
archived proposal one extra draw before giving up. Sloop omits the
shared-block rule and Dinghy uses a donor half an archive away.

The fixed-clock runs compare two changes to the window checks against
Spinnaker. Both reproduced 400 routes exactly, with measured time
savings below 0.4 percent. See timing.csv. The separate sampling probe
uses monotonic time because process-clock overhead swamped the initial
measurements. The chain data in time_samples.csv overlap the parent
moves. Treat those time estimates as approximate.

Reliability
-----------
""")
 legal=read('coverage')
 print(f"{sum(int(q['legal'])for q in legal):,} legal solver outputs across {len(legal)} runs. This counts")
 print('controls, diagnostic runs and stress slices, excluding the 400 separate')
 print('assignment results and 50 extra smoke checks per submitted build.\n')
 for r in read('releases'):
  n=r['solver'][:-4]
  a=read(n+'guard');v=read(n+'_cliffs')+read(n+'_density')
  print(n,len(a),'tight-budget checks and',sum(1 for q in v if q['arm']==n),'checks around thresholds.')
 print("""
The budget checks used 2% and 5% cuts with a valid witness for each
case and ROUTE_TL=4.0. The boundary checks include the original size,
mobility and density thresholds. Some subgroups lost points. Individual
boundaries have too few cases to rule out a score discontinuity.
All submitted files were checked with GCC 14.2 in GNU C++23 mode,
plus the local scorer and an independent validator. The official
timings above are the relevant ones for the five-second limit.
""")
if __name__=='__main__':
 releases()
 with (d/'report.txt').open('w')as stream,contextlib.redirect_stdout(stream):summarize()
