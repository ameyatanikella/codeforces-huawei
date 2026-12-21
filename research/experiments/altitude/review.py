from pathlib import Path
import csv,re,hashlib
from collections import defaultdict
root=Path('research/results');d=Path(__file__).parent
s=(root/'altitude.md').read_text()
links=re.findall(r'\]\(([^)]+)\)',s)
for p in links:
 if not p.startswith('https://'):assert (root/p).is_file(),p
data=list(csv.DictReader(open(root/'official_results.csv')))
assert len([x for x in data if x['version']=='sundial_g23'])==25
assert len([x for x in data if x['version']=='v39b_g23'])==25
for x in (d/'checksums.log').read_text().splitlines()[1::2]:
 h,p=x.split();assert hashlib.sha256(Path(p).read_bytes()).hexdigest()==h
print('Report references OK',len(links),'ledger rows',len(data),'source SHA-256 checks OK')
