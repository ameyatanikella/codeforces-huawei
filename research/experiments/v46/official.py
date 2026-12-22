"""Validate and append one browser-verified G++23 submission. Never submits."""
from pathlib import Path
from decimal import Decimal as D
import csv,io,sys,hashlib,statistics,random
from common import pack
digest=pack.digest
folder=Path('research/results/v46')
ledger=folder.parent/'official_results.csv'
def main(record,append=False):
 head,*lines=Path(record).read_text().strip().splitlines()
 label,sid,shown,checksum=head.split()
 assert label.startswith('v46') and label.endswith('_g23') and sid.isnumeric()
 file=Path('versions/compact/'+label.split('_')[0]+'.cpp')
 assert digest(file.read_text().rstrip())[2]==checksum
 assert len(lines)==25
 rows=[[label,str(i),*s.split()] for i,s in enumerate(lines,1)]
 for r in rows:
  assert len(r)==5
  assert 0<=int(r[2])<=5000 and 0<int(r[3])<=256
  s=D(r[4])
  assert 0<=s<=100 and s.as_tuple().exponent>=-10
  r[4]=format(s,'.10f')
 total=lambda rows:sum(round(D(x[4]),3)for x in rows)
 assert total(rows)==D(shown),(total(rows),shown)
 old=ledger.read_bytes()
 body=list(csv.reader(io.StringIO(old.decode())))
 assert body.pop(0)==['version','test','time_ms','mem_mb','points']
 matches=[r for r in body if r[0]==label]
 assert not matches or matches==rows
 print('https://codeforces.com/contest/2291/submission/'+sid)
 print(label,'displayed',shown,'raw',sum(D(x[4]) for x in rows),'mean_ms',statistics.mean(int(x[2])for x in rows),'max_ms',max(int(x[2])for x in rows),'max_mb',max(int(x[3])for x in rows))
 for base in ('v38_original_g23','v36d_g20','v36d_g23','v43_g23'):
  q=[r for r in body if r[0]==base]
  assert len(q)==25 and all(y[1]==x[1] for y,x in zip(q,rows))
  changed=[D(x[4])-D(y[4]) for y,x in zip(q,rows)]
  rng=random.Random(444713)
  z=list(map(float,changed)); CI=sorted(sum(rng.choices(z,k=25)) for i in range(16000))
  print('vs',base,format(total(rows)-total(q),'+.3f'),'W/L/T',sum(x>0 for x in z),sum(x<0 for x in z),z.count(0),'raw 95%',round(CI[399],3),round(CI[15599],3))
 if append and not matches:
  assert old.endswith(b'\n') and old==ledger.read_bytes()
  with ledger.open('a',newline='') as f:csv.writer(f).writerows(rows)
  assert ledger.read_bytes().startswith(old)
  assert list(csv.reader(ledger.open()))[-25:]==rows
  print('appended',len(rows))
if __name__=='__main__':main(sys.argv[1],'--append' in sys.argv)
