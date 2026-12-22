from pathlib import Path
import zipfile,hashlib,csv
here=Path.cwd();root=here.parents[2]
out=root/'research/evidence/v22_evidence.zip'
src=Path('../../../versions/compact/v22.cpp').read_bytes()
assert src==Path('compact.cpp').read_bytes()
assert len(src)+src.count(b'\n')<=65536
assert Path('../../../v20.cpp').read_bytes()==Path('../../../versions/compact/v20.cpp').read_bytes()
assert Path('candidate.cpp').read_bytes()==Path('../../sources/former_names/solver_v22.cpp').read_bytes()
hist='calibration.csv replay.csv blind_paired_v21.csv findings.md calibrate.py'
content=[root/f for f in ['versions/compact/v20.cpp','versions/compact/v21.cpp','versions/compact/v22.cpp','scorer/local_scorer.cpp','research/results/official_results.csv','research/results/analyses/v22_analysis.md','research/sources/former_names/solver_v22.cpp','research/experiments/calib/gen_param.py','research/experiments/research_shadow/picks2.json','research/experiments/research_shadow/picks1x.json','research/experiments/research_shadow/targets.json']]
content+=list((root/'research/tests/ex').glob('ex?.*'))
content+=[here.parent/'v21'/x for x in hist.split()]
exts=['.csv','.py','.cpp','.inc','.log','.sh','.md','.diff','.txt']
content+=[p for p in here.iterdir() if p.is_file() and p.suffix in exts and p.name not in {'lab.cpp','temp.cpp'}]
content=sorted(set(content))
for f,n in [('final.csv',600),('full.csv',75),('second.csv',500),('confirm.csv',388),('adverse.csv',150)]:
 r=list(csv.DictReader(open(f)));assert len(r)==n and all(x['valid']=='1' for x in r)
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=8) as z:
 for f in content:z.write(f,f.relative_to(root))
 z.writestr('SHA256SUMS.txt',''.join(hashlib.sha256(f.read_bytes()).hexdigest()+'  '+str(f.relative_to(root))+'\n' for f in content))
with zipfile.ZipFile(out) as z:
 assert not z.testzip()
 assert z.read('versions/v22.cpp')==src
 for line in z.read('SHA256SUMS.txt').decode().splitlines():
  h,p=line.split('  ',1);assert h==hashlib.sha256(z.read(p)).hexdigest()
 print(len(z.namelist()),out,out.stat().st_size)
