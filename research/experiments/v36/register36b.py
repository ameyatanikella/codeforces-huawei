"""Confirm the checked-in submission and source against the checkpoint record."""
from pathlib import Path
import hashlib,json,os
entries=json.loads(Path("promotions_b.json").read_text())
entry=entries[-1]
for name,digest in entry['hashes'].items():
 if name.endswith('.cpp'):
  a=Path(name).read_bytes()
  assert hashlib.sha256(a).hexdigest()==digest,(name,digest)
  if name.startswith('../../../versions/compact/'):
   assert a.count(b'\r')==0 and len(a)+a.count(b'\n')<=65536
   print(name,'LF',len(a),'newlines',a.count(b'\n'),'CRLF',len(a)+a.count(b'\n'),digest)
