from pathlib import Path
import zipfile,hashlib,csv
here=Path.cwd();root=here.parents[2]
out=root/'research/evidence/v21_evidence.zip'
src=Path('../../../versions/compact/v21.cpp').read_bytes()
assert src==Path('compact.cpp').read_bytes()
assert len(src)+src.count(b'\n')<=65536
assert Path('../../../v20.cpp').read_bytes()==Path('../../../versions/compact/v20.cpp').read_bytes()
assert Path('candidate.cpp').read_bytes()==Path('../../sources/former_names/solver_v21.cpp').read_bytes()
content=[root/f for f in ['versions/compact/v20.cpp','versions/compact/v21.cpp','scorer/local_scorer.cpp','research/results/official_results.csv','research/results/analyses/v21_analysis.md','research/sources/former_names/solver_v21.cpp','research/experiments/calib/gen_param.py','research/experiments/research_shadow/picks2.json','research/experiments/research_shadow/targets.json']]
content+=list((root/'research/tests/ex').glob('ex?.*'))
items='audit.py bench.py calibrate.py decide.py evidence.py free_bound.py measure.py mkhold.py mkblind.py oracle.py report.py replay-final.sh verify.cpp base.cpp assemble.py finalbuild.py shrink.py candidate.cpp compact.cpp v21.diff pretty.py package.py reporthead.md cost.md findings.md observation.txt reproducibility.md make_report.py list.py verify.cpp'
content += [here/x for x in items.split()]
for pattern in ('r[0-9]*.py','*.inc','*.csv','freeze1/*.csv','freeze1/compact.cpp','freeze1/candidate.cpp','freeze1/finalbuild.py','assembly.log','verification.log','release.log','check.log','oracle.log','rss.log','free_bound.log','promotion.log','repeat.log','test_rank.py'):
 content += list(here.glob(pattern))
content=sorted(set(f for f in content if f.name not in ['r5.csv','holdout.csv','paired_v21.csv'] or f.parent.name=='freeze1'))
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED,compresslevel=8) as z:
 for f in content:z.write(f,f.relative_to(root))
 z.writestr('SHA256SUMS.txt',''.join(hashlib.sha256(f.read_bytes()).hexdigest()+'  '+str(f.relative_to(root))+'\n' for f in content))
with zipfile.ZipFile(out) as z:
 assert not z.testzip()
 assert z.read('versions/v21.cpp')==src
 print(len(z.namelist()),out,out.stat().st_size)
