from pathlib import Path
import os,zipfile,hashlib
exp=Path(__file__).resolve().parent
root=exp.parents[2]
target=root/'research/evidence/v27_evidence.zip'
files={}
for pat in '''versions/compact/v20.cpp versions/compact/v26b.cpp versions/compact/v27b.cpp research/sources/former_names/solver_v27b.cpp research/results/scorecards/v27b_default_time.csv versions/compact/v27.cpp v20.cpp scorer/local_scorer.cpp
research/sources/former_names/solver_v27.cpp research/results/analyses/v27_analysis.md research/results/official_results.csv
research/results/scorecards/v26b_official.csv research/results/scorecards/v27_default_time.csv research/tests/ex/*.in
research/experiments/v26/comparison.csv research/experiments/v26/release_b.cpp research/experiments/v26/pack.py
research/experiments/research_v20/bench_shadow_holdout/*.in research/experiments/calib/gen_param.py
research/experiments/research_shadow/picks1x.json research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json
research/experiments/research_v20/improvement_holdout_inputs/dr/dr_0[12].in'''.split():
 paths=list(root.glob(pat));assert paths,pat
 for p in paths:files[str(p.relative_to(root))]=p
for tag in ['v25','v26']:
 for name in ('fresh.py','axes.py','shift.py'):
  p=exp.parent/tag/name;files[str(p.relative_to(root))]=p
for p in exp.iterdir():
 if not p.is_file() or p.name in ['lab.cpp','prep.py','configure.py','accelerated_setup.py','archive.log','extracted.log']:continue
 if p.suffix in ('.sh','.py','.md','.inc','.csv','.log','.diff','.txt','.cpp') or p.name.startswith('log'):files[str(p.relative_to(root))]=p
for t in ['prec','plant','cost','rand','risk']:
 for n in ['010','060','500']:
  k=f'research/tests/tests/{t}_{n}.in';files[k]=root/k
orders=sorted((Path(os.getenv('BINDIR','/tmp/ic27'))/'orders').glob('*.out'))
assert len(orders)==75
for p in orders:files['research/experiments/v27/orders/'+p.name]=p
fast=sorted((Path(os.getenv('BINDIR','/tmp/ic27'))/'ordersfast').glob('*.out'))
assert len(fast)==75
for p in fast:files['research/experiments/v27/ordersfast/'+p.name]=p
manifest=[]
with zipfile.ZipFile(target,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3) as z:
 for k,p in sorted(files.items()):
  data=p.read_bytes();manifest.append(hashlib.sha256(data).hexdigest()+'  '+k)
  z.writestr(k,data)
 z.writestr('SHA256SUMS','\n'.join(manifest)+'\n')
with zipfile.ZipFile(target)as z:assert z.testzip() is None
print(target,len(files),target.stat().st_size)
