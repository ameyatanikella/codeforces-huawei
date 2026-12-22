from pathlib import Path
import os,hashlib,zipfile,csv
exp=Path(__file__).resolve().parent
b=Path(os.environ['BINDIR'])
root=exp.parents[2];Z={}
def add(p,k=None):
 assert p.is_file(),p
 Z[str((p if k is None else k).relative_to(root))]=p
for x in ('v20','v27b','v33b','v33c','v34'):add(root/'versions/compact'/(x+'.cpp'))
add(root/'scorer/local_scorer.cpp')
for x in ['solver_v27b.cpp','solver_v34.cpp']:add(root/'research/sources/former_names'/x)
for x in ['official_results.csv','v33_judge_scorecard.csv','v34_analysis.md','v34_holdout.csv','v34_comparison.csv']+[v+'_default_time.csv'for v in 'v23 v24 v25 v26b v27b v33b v33c'.split()]:add(root/'research/results'/x)
for p in (root/'research/tests/ex').glob('*.in'):add(p)
for t in 'prec plant risk rand cost'.split():
 for n in ('060','500'):add(root/f'research/tests/tests/{t}_{n}.in')
for p in exp.iterdir():
 if p.name in ('axes.py','setup.log','bundle.log','unpack.log','bundle.sha256'):continue
 if p.suffix in ('.cpp','.inc','.log','.diff','.csv','.py','.sh','.md','.sha256','.json')and p.is_file():add(p)
for tag in ['trial','normal','trial_retry','normal_retry','factor','baseline','ns','ns_retry','gs','ls1','ls1_retry']:
 if (b/tag).is_dir():
  files=list((b/tag).glob('*.out'));assert len(files)==len(list(csv.DictReader(open(tag+'.csv')))),tag
  for f in files:add(f,exp/'orders'/tag/f.name)
for f in b.glob('p1_*.out'):add(f,exp/'orders/probe'/f.name)
dest=root/'research/evidence/v34_evidence.zip';dest.parent.mkdir(exist_ok=True)
manifest=[]
with zipfile.ZipFile(dest,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=5)as z:
 for k,p in sorted(Z.items()):
  d=p.read_bytes();manifest.append(hashlib.sha256(d).hexdigest()+'  '+k);z.writestr(k,d)
 z.writestr('SHA256SUMS','\n'.join(manifest)+'\n')
with zipfile.ZipFile(dest)as z:assert z.testzip()is None
print(dest,len(Z),dest.stat().st_size)
