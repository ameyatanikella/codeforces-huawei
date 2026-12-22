"""Publish the specifically requested mixed 3..15 cut candidate for a user trial."""
from publish37 import *
from pathlib import Path
import sys
data,human,small=sources('crown37')
version='v37c'
assert data['parent_sha256']==sha(ROOT/'versions/compact/v36d.cpp')
assert data['crlf']<=65536
tag='reroute37'
plan,rows=read_panel(tag)
assert plan['baseline']=='v36d'
k=next(a for a in plan['arms']if a['name']=='k3')
assert sha(Path(k['source']))==k['source_sha']=='d64b289f7fef962b3c89c83455e01042f1811163aba6341e6c26e51cfce17052'
records=[r for r in rows if r['arm']=='k3']
assert len(records)==50 and all(r['status']=='OK' for r in records)
assert (E/'checkreroute.log').read_text().count('Verified 76320 simultaneous exchanges')==2
text=human.read_text().replace('Routing v37.', 'Routing v37c.')
record=dict(data,version=version,panels=[],initial_screen=dict(tag=tag,method='k3',instrumented_source=k['source_sha']),published_source=hashlib.sha256(text.encode()).hexdigest())
diff=''.join(difflib.unified_diff((ROOT/'research/sources/former_names/solver_v36d.cpp').read_text().splitlines(True),text.splitlines(True),fromfile='solver_v36d.cpp',tofile='solver_v37c.cpp'))
pre=''.join(difflib.unified_diff(human.read_text().splitlines(True),Path(k['source']).read_text().splitlines(True),fromfile='crown37.cpp',tofile='k3.cpp'))
for p,v in [(E/'v37c.lock.json',json.dumps(record,sort_keys=True,indent=2)+'\n'),(E/'v37c_vs_v36d.diff',diff),(E/'v37c_counters.diff',pre),(ROOT/'research/sources/former_names/solver_v37c.cpp',text),(E/'release/v37c.cpp',small.read_bytes()),(ROOT/'versions/compact/v37c.cpp',small.read_bytes())]:
 immutable(p,v,'--verify' in sys.argv)
print('Verified',sha(ROOT/'versions/compact/v37c.cpp'))
