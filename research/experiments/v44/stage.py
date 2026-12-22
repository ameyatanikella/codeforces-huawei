"""Save a verified release. Avoid changing existing versions or the compact parent."""
import sys,difflib,hashlib,json,re,csv
from pathlib import Path
from pack import b,base,digest
from same import check
d=Path('research/experiments/v44')
r=Path('research/results/v44')
def publish(tag,name,panels):
 assert re.fullmatch(r'v44[a-z]+|v4[5-9][a-z]*|v[5-9][0-9][a-z]*',tag)
 code=b/(name+'.cpp')
 src=(b/(name+'_readable.cpp')).read_text().replace('Routing v38.', 'Routing '+tag+'.')
 check(src,code)
 full=code.read_bytes()
 assert len(full)+full.count(b'\n')<=65536
 h=hashlib.sha256((b/name).read_bytes()).hexdigest()
 for panel in panels:
  q=json.loads((b/panel/'manifest.json').read_text())
  assert q['hashes'][name]==h and set(['v36d','v38_original','repeat'])<=set(q['arms'])
  stats=[x for x in csv.DictReader((r/(panel+'.csv')).open())if x['arm'] in ('v38_original','repeat','v36d',name)]
  assert len(stats)==4*len(q['inputs']) and all(x['status']=='OK' for x in stats)
  print(panel,len(stats)//4,'cases, valid')
 edits=b/(name+'.edits')
 assert digest(full.decode().rstrip())==json.loads(edits.read_text())[-1]
 file=Path('versions/compact/'+tag+'.cpp');rd=Path('research/sources/former_names/solver_'+tag+'.cpp')
 delta=''.join(difflib.unified_diff(base().splitlines(True),src.splitlines(True),fromfile='research/sources/former_names/solver_v38_original.cpp',tofile=str(rd)))
 payload={file:full,rd:src.encode(),d/(tag+'_relative_to_original.diff'):delta.encode(),Path('bin/'+tag):(b/name).read_bytes(),r/(tag+'.sha256'):(hashlib.sha256(full).hexdigest()+'  '+str(file)+'\n').encode()}
 for path,t in payload.items():assert not path.exists()or path.read_bytes()==t,path
 for path,t in payload.items():
  if not path.exists():path.write_bytes(t)
 Path('bin/'+tag).chmod(0o755)
 print(file,len(full),len(full)+full.count(b'\n'),hashlib.sha256(full).hexdigest())
if __name__=='__main__':publish(sys.argv[1],sys.argv[2],sys.argv[3:])
