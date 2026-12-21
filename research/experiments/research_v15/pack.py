from pathlib import Path as P
from zipfile import ZipFile,ZIP_DEFLATED
import hashlib,csv
names='''README.md routing_v15_research.md
solver_v14.cpp local_scorer.cpp official_results.csv gen_param.py hardset.manifest fpset.manifest
bench.py mk.py parents.py parents.csv
crossover.cpp cross.sh crossover.csv countone.py splice.inc splice.py splice.sh splice.cpp splice.csv
one.inc one.py one.sh one.cpp one.csv tiny.py tiny.log results.py combos.log opportunity.py opportunity.log opportunity.csv
replica.cpp.inc build.py rep.cpp worm.inc worm.py worm.cpp jump.py jump.cpp
candidate.py gap_experiment.cpp make_submit.py gap_compact.cpp smoke.log smoke_replay.sh
cpu.py validate.sh confirm.py confirmstats.py confirmstats.log
statistics15.py analysis.py report.py isolate.py analysis.log
boundbuild.py coupled.inc coupled.cpp bounds.py coupled.csv coupled.log pricing.py price.cpp
'''.split()
for k,n in [('screen',240),('fixes',240),('jumps',240),('focus',288),('holdout',384),('confirm',96),('prices',192)]:
 rows=list(csv.DictReader(open(k+'.csv')))
 assert len(rows)==n and all(float(r['points'])>0 for r in rows)
 names.extend([k+'.csv',k+'.log'])
for k in ['solutions','smoke_inputs']:names.extend([str(f) for f in sorted(P(k).rglob('*')) if f.is_file() and not f.name.startswith('.')])
assert len(names)==len(set(names))
for k in names:assert P(k).stat().st_size>0
assert 'PLACEHOLDER' not in P('routing_v15_research.md').read_text()
root='routing_v15/'
path=P('routing_v15_evidence.zip')
with ZipFile(path,'w',compression=ZIP_DEFLATED,compresslevel=8) as z:
 for k in names:z.write(k,root+k)
 z.writestr(root+'SHA256SUMS',''.join(hashlib.sha256(P(k).read_bytes()).hexdigest()+'  '+k+'\n' for k in names))
with ZipFile(path) as z:
 assert z.testzip() is None
 print(len(names),path.stat().st_size)
