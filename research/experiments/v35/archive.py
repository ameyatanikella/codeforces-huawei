from pathlib import Path
import zipfile, os, hashlib
root=Path('../../..').resolve();d=Path(os.environ['D']).resolve()
dest=root/'research/evidence/v35_evidence.zip'
paths={}
def add(p,name=None):
 if not p.is_file():raise RuntimeError(p)
 paths[name or str(p.resolve().relative_to(root))]=p
for rel in ['scorer/local_scorer.cpp','versions/compact/v20.cpp','versions/compact/v27b.cpp','versions/compact/v35.cpp','versions/compact/v35b.cpp',
 'research/sources/former_names/solver_v27b.cpp','research/sources/former_names/solver_v35.cpp','research/sources/former_names/solver_v35b.cpp',
 'research/results/scorecards/v27b_official.csv','research/results/scorecards/v35_default_time.csv','research/results/scorecards/v35b_default_time.csv','research/results/analyses/v35_analysis.md']:
 add(root/rel)
for f in Path('.').glob('*'):
 if f.is_file():add(f)
for rel in ['v27/shrink.py','v27/release_b.cpp','v27/verifyfast.cpp','v27/axes.py','v27/shift.py','v27/configure.inc','v27/depth.inc','calib/gen_param.py','research_shadow/targets.json','research_shadow/picks2.json']:
 add(Path('..')/rel)
for f in Path('../research_v20/bench_shadow_holdout').glob('*.in'):add(f)
for n in ['010','060','500']:
 for g in ['cost','prec','plant','risk','rand']:add(Path('../../tests/tests',g+'_'+n+'.in'))
add(Path('../../tests/ex/ex1.in'))
for panel in ['standard','standard_b','confirm','confirm_b','stress','stress_b','controlled','controlled_b','margin','witness','tracking']:
 for f in (d/panel).glob('*'):
  if f.is_file() and f.stat().st_size:add(f,'orders/'+panel+'/'+f.name)
for f in Path('.').glob('*_relaxed.out'):
 add(d/'dev0'/(f.stem.removesuffix('_relaxed')+'.in'),'witness/'+f.stem.removesuffix('_relaxed')+'.in')
with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED,compresslevel=4)as z:
 h=''
 for name,p in sorted(paths.items()):
  data=p.read_bytes();z.writestr(name,data)
  h+=hashlib.sha256(data).hexdigest()+'  '+name+'\n'
 z.writestr('SHA256SUMS',h)
print(len(paths),'files plus manifest,',dest.stat().st_size,'bytes')
