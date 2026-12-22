"""Create result tables and preserve build details for the checked checkpoint."""
import csv,hashlib,json,difflib,sys,subprocess
from pathlib import Path
src=Path('../../sources/former_names')
res=Path('../../results')
def save(target,names):
 output=res/('v36b_'+target+'.csv')
 with output.open('w') as g:
  w=csv.writer(g)
  for j,name in enumerate(names):
   f=csv.DictReader(open(name+'.csv'))
   if j==0:w.writerow(['run',*f.fieldnames])
   for row in f:
    if row['arm']=='guardpacked':row['arm']='v36b'
    w.writerow([name,*row.values()])
save('default_time',['graphredo'])
save('validation',['guardfresh','coraledge'])
p=src/'solver_v36b.cpp'
for name in ('v27b','v36'):
 a=src/('solver_'+name+'.cpp')
 Path('guard_vs_'+name+'.diff').write_text(''.join(difflib.unified_diff(a.read_text().splitlines(True),p.read_text().splitlines(True),fromfile=str(a),tofile=str(p))))
data=json.loads(Path('promotions_b.json').read_text())[-1]
data.update(compiler=subprocess.check_output(['g++','--version'],text=True),flags=['-O3','-march=native','-std=c++20','-Wall'])
data['files']={str(p):hashlib.sha256(p.read_bytes()).hexdigest()for p in [src/'solver_v27b.cpp',src/'solver_v36.cpp',p,Path('../../../versions/compact/v36b.cpp'),Path('../../../scorer/local_scorer.cpp'),Path('packseq.py'),Path('builder.py'),Path('shortclock.py'),Path('recount.inc')]}
Path('guard_manifest.json').write_text(json.dumps(data,indent=2)+'\n')
