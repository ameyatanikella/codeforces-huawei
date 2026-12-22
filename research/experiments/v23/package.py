from pathlib import Path
import zipfile,hashlib,csv,sys
here=Path.cwd();root=here.parents[2]
out=root/'research/evidence/v23_evidence.zip'
src=Path('../../../versions/compact/v23.cpp').read_bytes()
assert src==Path('ready.cpp').read_bytes()
assert len(src)+src.count(b'\n')<=65536
assert Path('../../../v20.cpp').read_bytes()==Path('../../../versions/compact/v20.cpp').read_bytes()
assert Path('release.cpp').read_bytes()==Path('../../sources/former_names/solver_v23.cpp').read_bytes()
hist='calibration.csv replay.csv blind_paired_v21.csv findings.md calibrate.py'
content=[root/f for f in ['scorer/local_scorer.cpp','research/results/official_results.csv','research/results/analyses/v23_analysis.md','research/sources/former_names/solver_v23.cpp','research/experiments/calib/gen_param.py','research/experiments/research_shadow/picks2.json','research/experiments/research_shadow/picks1x.json','research/experiments/research_shadow/targets.json','research/experiments/research_family/solver_v17_densegate_submit.cpp']]
content+=[root/'versions/compact'/('v%d.cpp'%i)for i in (15,16,17,18,20,21,22,23)]
content+=list((root/'research/tests/ex').glob('ex?.*'))
content+=[here.parent/'v21'/x for x in hist.split()]
content+=[here.parent/'v22'/x for x in ['final.csv','second.csv','research.md']]
exts=['.csv','.py','.cpp','.inc','.log','.sh','.md','.diff','.txt']
content+=[p for p in here.iterdir() if p.is_file() and p.suffix in exts and p.name not in {'lab.cpp','temp.cpp','separate.py','trial.cpp','verify_lift.cpp'}]
content += [root/'research/results/scorecards/v23_default_time.csv',root/'research/tests/tests/cost_500.in',root/'v20.cpp']
content += list((here.parent/'research_v20/bench_shadow_holdout').glob('*.in'))
content += list((here/'orders').glob('*.out'))
assert len(list((here/'orders').glob('*.out')))==75
content=sorted(set(content))
if 'draft' not in sys.argv:
 for f,n in [('confirm.csv',680),('standard.csv',75),('final.csv',420),('full.csv',75),('broad.csv',600),('controls.csv',180),('smoke2.csv',40)]:
  r=list(csv.DictReader(open(f)));assert len(r)==n and all(x['valid']=='1' for x in r)
assert list(csv.DictReader(open('v22_judge.csv')))==list(csv.DictReader(open('../../results/official_results.csv')))[-25:]
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=8) as z:
 for f in content:z.write(f,f.relative_to(root))
 z.writestr('SHA256SUMS.txt',''.join(hashlib.sha256(f.read_bytes()).hexdigest()+'  '+str(f.relative_to(root))+'\n' for f in content))
with zipfile.ZipFile(out) as z:
 assert not z.testzip()
 assert z.read('versions/v23.cpp')==src
 for line in z.read('SHA256SUMS.txt').decode().splitlines():
  h,p=line.split('  ',1);assert h==hashlib.sha256(z.read(p)).hexdigest()
 print(len(z.namelist()),out,out.stat().st_size)
