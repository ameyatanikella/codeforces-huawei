from pathlib import Path
import csv,json,hashlib,shutil,zipfile,platform,subprocess
w=Path('/tmp/routing_direction_940');dest=Path('/Users/ameya/Downloads/files/routing/research_940');project=dest.parent
report=dest/'routing_alternative_direction.md';s=report.read_text()
blocks=json.loads((w/'screen_summary.json').read_text());dual=json.loads((w/'dual_screen_summary.json').read_text());cost=json.loads((w/'cost_screen_summary.json').read_text());hold=json.loads((w/'holdout_summary.json').read_text())
rows=[('Separated blocks','Development',blocks['blocks']['pct_vs_base'],10,10),('Three cooling periods','Development',blocks['reheat']['pct_vs_base'],4,16),('Blocks + cooling','Development',blocks['both']['pct_vs_base'],8,12)]
for label,arm in [('Closure filter only','legal'),('Assignment dual ranking','dual'),('Raw/dual mixture','mix')]:r=dual[arm];rows.append((label,'Development',r['percent'],r['wins'],r['losses']))
for label,arm in [('Adjacency-cost ranking, eta=1','cost'),('Adjacency-cost ranking, eta=0.25','cost25'),('Raw/cost mixture','costmix')]:r=cost[arm];rows.append((label,'Development',r['percent'],r['wins'],r['losses']))
for label,arm in [('Disabled-feature control','control'),('Closure filter only','legal'),('Assignment dual ranking','dual')]:r=hold[arm];rows.append((label,'Fresh validation',r['percent'],r['wins'],r['losses']))
table='| Variant | Screen | Total change vs v3.1 | Wins / losses |\n|---|---|---:|---:|\n'+'\n'.join(f'| {a} | {b} | {p:+.3f}% | {win} / {loss} |'for a,b,p,win,loss in rows)
table+='\n\nDevelopment comparisons have 20 paired runs each. Fresh validation has 40 paired runs (20 inputs, two solver seeds); the disabled control also has one tie. Across the four screens, all **460 output permutations** passed the supplied scorer.\n\n'
table+='The fresh dual result is +0.0938% versus the original binary, but **-0.0131% versus the disabled-feature control**. A 10,000-resample bootstrap clustered by input, keeping both solver seeds together, gives an illustrative 95% interval of **[-0.241%, +0.244%]** for the latter comparison. This interval describes these synthetic inputs; it does not quantify official-test uncertainty.\n\n'
table+='Additional correctness checks passed: 300 random assignment problems against 2,135,620 exhaustive assignments (optimal objective, dual feasibility and complementary slackness), and 3,550,714 forced-edge upper-bound comparisons across 513,058 routes on 80 small cases. These harnesses used ASan/UBSan.\n\n'
table+='The bound probe on 20 fresh inputs eliminated **zero edges**. Its score upper bounds were 23.1% to 100.5% above the baseline scores: these are loose upper limits, not available gains. Outside the correlated-risk family, 88.6%–100% of saved baseline route edges already belonged to the original top-24 candidate lists. Coverage does not prove candidate selection is optimal, but it weakens the case for expecting a large improvement from simple reranking.\n'
s=s.replace('<!-- RESULTS -->',table)
decision='''**Keep v3.1. None of these variants supports a claim of reaching 930.** The new direction is technically valid but its inexpensive implementations have not earned promotion. The fresh control comparison is effectively a tie, and the relaxed cost bounds are too loose to prune.

The most useful follow-up from this work is a **constraint-aware cost relaxation**, before adding another ranking weight. The scheduling lower bound currently discards precisely the windows and precedence that keep the observed cost far above unconstrained Smith cost. A cheap first strengthening is to charge each mandatory ordered pair its forced cost, and each unordered pair its cheaper orientation. If i must precede j (through the precedence closure or hi_i < lo_j), use O_i PIN_j instead of min(O_i PIN_j, O_j PIN_i). This is a valid pairwise lower bound even when the locally cheapest choices for the remaining pairs cannot all coexist. Combine it with the adjacency bound using a maximum; simply adding their improvements can double-count the same forced ordering cost. This strengthened bound is a proposed next experiment, not implemented or benchmarked here.

That diagnostic would answer whether a coupled scheduling/assignment method has enough useful structure to justify its runtime. It still would not establish the optimum on the hidden official tests. An improvement must beat the incumbent under equal total runtime on fresh instances, then receive an official G++20 comparison before replacing v3.1.
'''
s=s.replace('<!-- DECISION -->',decision);report.write_text(s)
e=dest/'evidence';e.mkdir(exist_ok=True)
for p in w.iterdir():
 if p.suffix in ['.py','.cpp','.inc','.csv','.json','.out']:shutil.copyfile(p,e/p.name)
shutil.copyfile(project/'solver_v3_1.cpp',e/'baseline_snapshot.cpp');shutil.copyfile(project/'calib/gen_param.py',e/'gen_param.py');shutil.copyfile(project.parent/'local_scorer.cpp',e/'local_scorer.cpp');shutil.copyfile(project/'official_results.csv',e/'official_results_snapshot.csv')
shutil.copyfile(project/'HANDOFF.md',e/'handoff_snapshot.md');shutil.copyfile(project/'solver_v3_2_notes.md',e/'v32_notes_snapshot.md');shutil.copyfile(project/'research_930/selector_comparison.md',e/'prior_selector_comparison.md')
(e/'verification.txt').write_text('''Recorded successful ASan/UBSan harness outputs:
PASS 200000 distant-block moves, including 69702 structurally feasible; order, cost, gain, risk and legality match full recomputation.
PASS 250 cases, 5966 forced arcs, 1514852 exhaustive permutations, including zero prices/outputs.
PASS 300 assignments, 2135620 permutations: optimal value, dual feasibility and complementary slackness.
PASS 80 cases, 513058 routes, 3550714 forced-edge upper-bound checks.
Timed output validation: screen.csv 100/100; dual_screen.csv 100/100; cost_screen.csv 100/100; holdout.csv 160/160.
Baseline hash unchanged: ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d.
''')
meta={'platform':platform.platform(),'compiler':subprocess.run(['c++','--version'],capture_output=True,text=True,check=True).stdout,'timed_build_flags':['-O2','-std=c++17'],'sanitizer_flags':['-O1','-g','-std=c++17','-fsanitize=address,undefined'],'baseline_sha256':hashlib.sha256((project/'solver_v3_1.cpp').read_bytes()).hexdigest(),'timed_output_count':460,'note':'Research variants exceed source limit and are not recommended for submission.'}
(e/'environment.json').write_text(json.dumps(meta,indent=2))
(e/'README.md').write_text('''# Reproduction and evidence

All results are synthetic local screens, not official submissions. Keep v3.1.

The exact executed scripts retain absolute paths to /tmp/routing_direction_940 and /Users/ameya/Downloads/files/routing. To replay elsewhere, change the w/root path assignments and the baseline path in the builders. The source snapshots are also supplied, so the binaries can be rebuilt directly without patching the builders.

1. Compile baseline_snapshot.cpp as baseline, experiment.cpp as experiment, dual_experiment.cpp as dual_experiment, cost_experiment.cpp as cost_experiment. Use c++ -std=c++17 -O2 SOURCE -o BINARY.
2. Compile local_scorer.cpp as local_scorer.
3. Generate each development input with python3 -I gen_param.py FAMILY_REP.in 500 SEED [family arguments from configs.json], with SEED=940100+REP. For validation use seeds 940200+REP and prefix the input name with holdout_. The generator is deterministic; input files are omitted to keep this archive compact.
4. Set the paths in screen.py, dual_screen.py, cost_screen.py or holdout.py, then run the desired screen. holdout.py generates its own fresh inputs first. All runners include disabled-feature controls and validate each output with the supplied scorer. They do not run solver processes concurrently.
5. analyze.py calculates paired totals; holdout_uncertainty.json records a bootstrap over input clusters, not independent individual solver runs.
6. Verification programs: verify.cpp, cost_verify.cpp, dual_verify.cpp, bound_verify.cpp. Compile with -O1 -g -fsanitize=address,undefined. Their includes refer to supplied source snapshots. dual_verify_source.cpp and bound_probe.cpp are included directly; their build scripts document instrumentation.
7. probe_run.py runs bound_probe on the first-RNG baseline validation routes and writes bounds.csv. It does not change the solver or prune its search.

Modes: ROUTE_NEW_BLOCK=0.20 enables separated blocks in experiment; ROUTE_RESTARTS=3 enables its three cooling periods. ROUTE_CANDIDATES selects 0=disabled, 1=closure-only, 2=dual, 3=raw/dual mixture, 4=cost eta1, 5=raw/cost mixture, 6=cost eta0.25. Modes 4-6 require cost_experiment. These programs default to disabled experimental features.

Wall-clock stopping is nondeterministic. Reproducing a score exactly is not expected. Development runs are exploratory; minor verifier compilation overlapped some development cases. The independent validation did not have research-launched concurrent compilation or benchmark tasks.

The archive contains saved output permutations, all per-run score/time CSVs, metadata, generator/scorer and solver source snapshots. SHA256SUMS.json covers its members except itself.
''')
manifest={p.name:hashlib.sha256(p.read_bytes()).hexdigest()for p in sorted(e.iterdir())if p.is_file()and p.name!='SHA256SUMS.json'};(e/'SHA256SUMS.json').write_text(json.dumps(manifest,indent=2))
z=dest/'routing_alternative_direction_evidence.zip'
with zipfile.ZipFile(z,'w',zipfile.ZIP_DEFLATED,compresslevel=9)as out:
 for p in sorted(e.iterdir()):out.write(p,arcname='routing_new_direction/'+p.name)
with zipfile.ZipFile(z)as f:assert f.testzip()is None
assert '<!--'not in s
print(json.dumps({'report':str(report),'report_words':len(s.split()),'archive':str(z),'archive_bytes':z.stat().st_size,'members':len(manifest)+1,'baseline_sha256':meta['baseline_sha256']},indent=2))
