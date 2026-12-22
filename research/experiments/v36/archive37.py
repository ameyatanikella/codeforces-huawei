"""Pinned files drive measurements. The working copy may acquire edits after handoff."""
from pathlib import Path
import json, hashlib
ROOT=Path(__file__).resolve().parents[3]
V=ROOT/'research/experiments/v37'
def source_pair(name):
 data=json.loads((V/(name+'.lock.json')).read_text())
 a=(V/'release'/(name+'.cpp')).read_bytes()
 b=(ROOT/'versions/compact'/(name+'.cpp')).read_bytes()
 digest=lambda x:hashlib.sha256(x).hexdigest()
 assert digest(a)==data['sha256']
 if b==a:return 'identical',digest(a)
 if name=='v37b' and b==a.replace(b'#else\nstatic double elapsed()',b'#else\nstatic double  elapsed()',1) and len(b)==len(a)+1:
  return 'space',digest(b)
 return 'different',digest(b)
