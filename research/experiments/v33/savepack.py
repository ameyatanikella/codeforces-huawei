from pathlib import Path
import re,hashlib,os,zipfile
exp=Path(__file__).resolve().parent
root=exp.parents[2]
files={}
def add(p):
 assert p.is_file(),p
 files[str(p.relative_to(root))]=p
for pat in '''versions/compact/v20.cpp versions/compact/v27b.cpp scorer/local_scorer.cpp
research/sources/former_names/solver_v27b.cpp research/results/analyses/v33_analysis.md
research/tests/ex/*.in research/experiments/research_v20/bench_shadow_holdout/*.in
research/experiments/research_v20/improvement_holdout_inputs/dr/dr_0[12].in
research/experiments/calib/gen_param.py
research/experiments/research_shadow/picks1x.json research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json
research/experiments/v27/shift.py research/experiments/v27/axes.py research/experiments/v27/fresh.py research/experiments/v27/freshfast.py'''.split():
 paths=list(root.glob(pat));assert paths,pat
 for p in paths:add(p)
for tag in ('v33','v33b','v33c'):
 add(root/'versions/compact'/(tag+'.cpp'));add(root/'research/sources/former_names'/('solver_'+tag+'.cpp'))
 add(root/'research/results'/(tag+'_default_time.csv'))
for t in ['prec','plant','cost','rand','risk']:
 for n in ['010','060','500']:add(root/f'research/tests/tests/{t}_{n}.in')
for p in exp.iterdir():
 if not p.is_file() or p.name in ['lab.cpp','prepare.py','variant.py','addC.py','make_external.py','queue.sh','after.sh','wait6.sh','stageB.sh','stageC.sh','stageX.sh','extracted.log','archive.log','check.log.old']:continue
 if p.suffix in ('.sh','.py','.md','.inc','.csv','.log','.diff','.txt','.cpp') or p.name.startswith('log'):add(p)
for folder in ('orders','ordersB','ordersC','external'):
 q=sorted((Path(os.getenv('BINDIR','/tmp/ic33'))/folder).glob('*.out'))
 assert len(q)==(150 if folder=='external' else 75)
 for p in q:files[f'research/experiments/v33/{folder}/'+p.name]=p
dest=root/'research/evidence/v33_evidence.zip';dest.parent.mkdir(exist_ok=True)
manifest=[]
with zipfile.ZipFile(dest,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3)as z:
 for k,p in sorted(files.items()):
  data=p.read_bytes();manifest.append(hashlib.sha256(data).hexdigest()+'  '+k);z.writestr(k,data)
 z.writestr('SHA256SUMS','\n'.join(manifest)+'\n')
with zipfile.ZipFile(dest)as z:assert z.testzip() is None
print(dest,len(files),dest.stat().st_size)
