"""Bundle proof for the exact source tested by the user. No executables."""
import os,sys,hashlib,zipfile,json,csv
from pathlib import Path
exp=Path(__file__).resolve().parent;D=Path(os.environ['D'])
root=exp.parents[2];target=root/'research/evidence/v36_evidence.zip'
def collect(files):
 for pat in '''v20.cpp versions/compact/v20.cpp versions/compact/v27b.cpp versions/compact/v36.cpp
 research/sources/former_names/solver_v27b.cpp research/sources/former_names/solver_v36.cpp scorer/local_scorer.cpp
 research/results/official_results.csv research/results/analyses/v36_analysis.md research/results/scorecards/v36_default_time.csv research/results/scorecards/v36_official.csv research/results/scorecards/v35b_official.csv
 research/experiments/research_v20/bench_shadow_holdout/*.in research/experiments/calib/gen_param.py
 research/experiments/research_shadow/picks2.json research/experiments/research_shadow/targets.json
 research/experiments/v35/confirm_b.csv research/experiments/v35/margin.csv
 research/experiments/v27/shrink.py research/experiments/v27/axes.py research/experiments/v27/shift.py
 research/tests/ex/*.in research/tests/tests_fp/*.in research/tests/tests_hard/*.in'''.split():
  paths=list(root.glob(pat));assert paths,pat
  for p in paths:files[str(p.relative_to(root))]=p
 for t in ['prec','plant','cost','rand','risk']:
  for n in ['010','060','500']:
   k=f'research/tests/tests/{t}_{n}.in';files[k]=root/k
 for p in exp.iterdir():
  if not p.is_file()or p.name.startswith(('archive.log','extracted.log','bundle.log','bundle36.log','isolated36.log','packaging.log')):continue
  if p.suffix in '.py .inc .cpp .txt .json .log .csv .md .sh .inputs .density .diff .meta'.split():files[str(p.relative_to(root))]=p
 for p in (exp/'witness').iterdir():
  if p.is_file():files[str(p.relative_to(root))]=p
def orders(files,names):
 for g in names:
  assert (exp/(g+'.inputs')).is_file()
  for r in csv.DictReader((exp/(g+'.csv')).open()):
   p=D/g/(r['file']+'_'+r['arm']+'.out')
   assert hashlib.sha256(p.read_bytes()).hexdigest()==r['sha256']
   files['research/experiments/v36/orders/'+g+'/'+p.name]=p
def save(files,target):
 tmp=target.with_suffix('.incoming')
 assert not tmp.exists(),tmp
 manifest=[]
 with zipfile.ZipFile(tmp,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=3) as z:
  for k,p in sorted(files.items()):
   data=p.read_bytes();manifest.append(hashlib.sha256(data).hexdigest()+'  '+k)
   z.writestr(k,data)
  z.writestr('SHA256SUMS','\n'.join(manifest)+'\n')
 with zipfile.ZipFile(tmp)as z:assert z.testzip() is None
 tmp.replace(target)
 print(target,len(files),target.stat().st_size,hashlib.sha256(target.read_bytes()).hexdigest())
if __name__=='__main__':
 files={};collect(files)
 orders(files,'stagecheck1 standard1 standard2 fresh1 coast1 alter1'.split())
 save(files,target)
