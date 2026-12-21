import json,hashlib
from pathlib import Path
z=json.load(open("promotions.json"))[0]
for k,d in z['hashes'].items():
 if k.endswith('.cpp'):assert hashlib.sha256(Path(k).read_bytes()).hexdigest()==d
