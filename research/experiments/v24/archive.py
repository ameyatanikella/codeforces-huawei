import zipfile,hashlib,os
from pathlib import Path
exp=Path(__file__).resolve().parent
root=exp.parents[2]
target=root/'research/evidence/v24_evidence.zip'
files=set()
for p in '''versions/compact/v20.cpp versions/compact/v23.cpp versions/compact/v24.cpp scorer/local_scorer.cpp
research/sources/former_names/solver_v24.cpp research/results/analyses/v24_analysis.md research/results/official_results.csv
research/results/scorecards/v23_official.csv research/results/scorecards/v24_default_time.csv research/tests/ex/*.in
research/experiments/v21/findings.md research/experiments/v21/replay.csv research/experiments/v22/final.csv
research/experiments/v22/second.csv research/experiments/v23/confirm.csv research/experiments/v23/release.cpp
research/experiments/research_v20/bench_shadow_holdout/*.in research/experiments/calib/gen_param.py
research/experiments/research_shadow/picks1x.json research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json'''.split():
 keep=list(root.glob(p));assert keep,p
 files.update(keep)
for pattern in ['*.py','*.inc','*.csv','*.diff','*.log','*.sh','verify.cpp','release.cpp','compact.cpp']:
 files.update(p for p in exp.glob(pattern) if p.name!='extracted.log')
for t in ['prec','plant','cost','rand','risk']:
 for n in ['010','060','500']:files.add(root/f'research/tests/tests/{t}_{n}.in')
files.update(root.glob('research/experiments/research_v20/improvement_holdout_inputs/dr/dr_0[12].in'))
files={str(p.relative_to(root)):p for p in files}
orders=sorted((Path(os.getenv('BINDIR','/tmp/ic24'))/'orders').glob('*.out'))
assert len(orders)==75
for p in orders:files['research/experiments/v24/orders/'+p.name]=p
digest=[]
with zipfile.ZipFile(target,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3)as z:
 for k,p in sorted(files.items()):
  data=p.read_bytes();digest.append(hashlib.sha256(data).hexdigest()+'  '+k)
  z.writestr(k,data)
 z.writestr('SHA256SUMS','\n'.join(digest)+'\n')
with zipfile.ZipFile(target)as z:assert z.testzip() is None
print(target,len(files),target.stat().st_size)
