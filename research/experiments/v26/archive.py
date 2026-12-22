import zipfile,hashlib,os
from pathlib import Path
exp=Path(__file__).resolve().parent
root=exp.parents[2]
target=root/'research/evidence/v26_evidence.zip'
files={exp/'posted.txt',exp/'release_b.cpp',exp/'compact_b.cpp',root/'versions/compact/v26b.cpp',root/'research/sources/former_names/solver_v26b.cpp',root/'research/results/scorecards/v26b_default_time.csv'}
for p in '''versions/compact/v20.cpp versions/compact/v25.cpp versions/compact/v26.cpp scorer/local_scorer.cpp
research/sources/former_names/solver_v26.cpp research/results/analyses/v26_analysis.md research/results/official_results.csv
research/results/scorecards/v25_official.csv research/results/scorecards/v26_default_time.csv research/tests/ex/*.in
research/experiments/v21/findings.md research/experiments/v21/replay.csv research/experiments/v22/final.csv
research/experiments/v22/second.csv research/experiments/v23/confirm.csv research/experiments/v25/confirm.csv research/experiments/v25/release.cpp
research/experiments/research_v20/bench_shadow_holdout/*.in research/experiments/calib/gen_param.py
research/experiments/research_shadow/picks1x.json research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json'''.split():
 keep=list(root.glob(p));assert keep,p
 files.update(keep)
for pattern in ['*.py','*.md','*.inc','*.csv','*.diff','*.log','*.sh','verify.cpp','release.cpp','compact.cpp']:
 files.update(p for p in exp.glob(pattern) if p.name not in {'compact_alternative.py','extracted.log','post.sh','resume.sh','post.log','prep.py','port.py','audit_checks.py','make_fixed.py','deep_pack.py','fixed.py','rigid.py','freeze.py','deep.py','repair_fixed.py','barrier_pack.py'})
for t in ['prec','plant','cost','rand','risk']:
 for n in ['010','060','500']:files.add(root/f'research/tests/tests/{t}_{n}.in')
files.update(root.glob('research/experiments/research_v20/improvement_holdout_inputs/dr/dr_0[12].in'))
files={str(p.relative_to(root)):p for p in files}
orders=sorted((Path(os.getenv('BINDIR','/tmp/ic26'))/'orders').glob('*.out'))
assert len(orders)==75
for p in orders:files['research/experiments/v26/orders/'+p.name]=p
for p in (Path(os.getenv('BINDIR','/tmp/ic26'))/'repeat').glob('*.out'):files['research/experiments/v26/repeat/'+p.name]=p
for p in Path('/tmp/ic25/orders').glob('*.out'):
 if p.name.endswith(('_v20.out','_v25.out')):files['research/experiments/v26/prior/'+p.name]=p
assert sum('/prior/' in f for f in files)==50
mapped=sorted((Path(os.getenv('BINDIR','/tmp/ic26'))/'mapped').glob('*.out'))
assert len(mapped)==250
for p in mapped:files['research/experiments/v26/mapped/'+p.name]=p
alternatives=sorted((Path(os.getenv('BINDIR','/tmp/ic26'))/'orders_b').glob('*.out'))
assert len(alternatives)==100
for p in alternatives:files['research/experiments/v26/orders_b/'+p.name]=p
digest=[]
with zipfile.ZipFile(target,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3)as z:
 for k,p in sorted(files.items()):
  data=p.read_bytes();digest.append(hashlib.sha256(data).hexdigest()+'  '+k)
  z.writestr(k,data)
 z.writestr('SHA256SUMS','\n'.join(digest)+'\n')
with zipfile.ZipFile(target)as z:assert z.testzip() is None
print(target,len(files),target.stat().st_size)
