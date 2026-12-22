"""Keep the latest validated checkpoint available. Do not overwrite local edits."""
import sys,os,json,hashlib,shutil
from pathlib import Path
origin=Path(os.environ['D'])
p=Path('promotions.json')
history=json.loads(p.read_text()) if p.exists() else []
name,a,b=sys.argv[1:]
assert not Path("posted36g20.txt").exists(), "v36 is frozen"
ops={Path('../../../versions/compact/v36.cpp'):origin/(b+'.cpp'),Path('../../sources/former_names/solver_v36.cpp'):origin/(a+'.cpp'),Path('../../../bin/v36'):origin/b}
sha=lambda path:hashlib.sha256(path.read_bytes()).hexdigest()
data={str(dst):sha(src) for dst,src in ops.items()}
for dst,src in ops.items():
 if dst.exists() and sha(dst)!=data[str(dst)]:
  assert history and history[-1]['hashes'][str(dst)]==sha(dst),f'User changes: {dst}'
raw=(origin/(b+'.cpp')).read_bytes()
assert b'\r' not in raw and len(raw)+raw.count(b'\n')<=65536
for dst,src in ops.items():
 tmp=dst.with_suffix('.v36tmp')
 assert not tmp.exists()
 shutil.copy2(src,tmp)
 assert sha(tmp)==data[str(dst)]
 tmp.replace(dst)
entry=dict(label=name,readable=a,compact=b,hashes=data)
if not history or history[-1]!=entry:history.append(entry)
p.write_text(json.dumps(history,indent=2)+'\n')
print(name,data)
