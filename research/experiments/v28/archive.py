from pathlib import Path
import os,zipfile,hashlib
exp=Path(__file__).resolve().parent
root=exp.parents[2]
target=root/'research/evidence/v28_evidence.zip'
files={}
for pat in '''versions/compact/v20.cpp versions/compact/v27b.cpp versions/compact/v28.cpp v20.cpp scorer/local_scorer.cpp
research/sources/former_names/solver_v28.cpp research/results/analyses/v28_analysis.md research/results/official_results.csv
research/results/scorecards/v27b_official.csv research/results/scorecards/v28_default_time.csv research/tests/ex/*.in
research/experiments/v27/fast.csv research/experiments/v27/release_b.cpp research/experiments/v27/verifyfast.cpp
research/experiments/research_v20/bench_shadow_holdout/*.in research/experiments/calib/gen_param.py
research/experiments/research_shadow/picks1x.json research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json
research/experiments/research_v20/improvement_holdout_inputs/dr/dr_0[12].in'''.split():
 paths=list(root.glob(pat));assert paths,pat
 for p in paths:files[str(p.relative_to(root))]=p
for tag in ['v26','v27']:
 for name in ('fresh.py','axes.py','shift.py'):
  p=exp.parent/tag/name;files[str(p.relative_to(root))]=p
for p in exp.iterdir():
 if not p.is_file() or p.name in ['lab.cpp','prep.py','generate.py','extend_check.py','prepare_b.py','extracted.log','archive.log','start.sh','prepare_d.py','select_d.py','head_d.py','tail_d.py','edit_report.py','wait_hold.sh','run_mech.sh','schedule_c.sh','wait_repeat.sh','schedule.sh','after.sh','follow.sh']:continue
 if p.suffix in ('.sh','.py','.md','.inc','.csv','.log','.diff','.txt','.cpp') or p.name.startswith('log'):files[str(p.relative_to(root))]=p
for t in ['prec','plant','cost','rand','risk']:
 for n in ['010','060','500']:
  k=f'research/tests/tests/{t}_{n}.in';files[k]=root/k
for folder in ('orders','orders_b','orders_c','orders_d','held_d','orders_final','scale','repeat'):
 orders=sorted((Path(os.getenv('BINDIR','/tmp/ic28'))/folder).glob('*.out'))
 assert len(orders)==(50 if folder=="held_d" else 100 if folder=="orders_final" else 75 if folder.startswith("orders")else 225)
 for p in orders:files[f'research/experiments/v28/{folder}/'+p.name]=p
for k in ('versions/compact/v28b.cpp','research/sources/former_names/solver_v28b.cpp','research/results/scorecards/v28b_default_time.csv'):files[k]=root/k
for k in ('versions/compact/v28c.cpp','research/sources/former_names/solver_v28c.cpp','research/results/scorecards/v28c_default_time.csv'):files[k]=root/k
for k in ('versions/compact/v28d.cpp','research/sources/former_names/solver_v28d.cpp','research/results/scorecards/v28d_default_time.csv'):files[k]=root/k
manifest=[]
with zipfile.ZipFile(target,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3) as z:
 for k,p in sorted(files.items()):
  data=p.read_bytes();manifest.append(hashlib.sha256(data).hexdigest()+'  '+k)
  z.writestr(k,data)
 z.writestr('SHA256SUMS','\n'.join(manifest)+'\n')
with zipfile.ZipFile(target)as z:assert z.testzip() is None
print(target,len(files),target.stat().st_size)
