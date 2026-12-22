"""Append only complete Codeforces verdicts verified against an upload."""
from contest_score import shown
from pathlib import Path
import sys,csv,hashlib,fcntl,io,decimal
D=Path('research/experiments/meridian')
name,number,total,ms,kb=sys.argv[1:]
raw=Path('versions/compact',name+'.cpp').read_bytes()
digest=hashlib.sha256(raw).hexdigest()
prior=name.startswith('k915')
origin=Path('research/experiments/kestrel915') if prior else D
assert any(r[0]==name and r[-1]==digest for r in csv.reader((origin/'smoke.tsv').open(),delimiter='\t'))
if prior:assert any(r[:2]==[number,name] for r in csv.reader((origin/'runs.tsv').open(),delimiter='\t'))
data=[r.split(',')for r in sys.stdin.read().strip().split()]
assert [int(r[0])for r in data]==list(range(1,26)) and all(len(r)==4 for r in data)
for r in data:r[3]=f'{decimal.Decimal(r[3]):.10f}'
assert sum(shown(r[3])for r in data)==decimal.Decimal(total)
assert int(ms)==max(int(r[1])for r in data)
tag=name+'_g23';rr=[[tag]+r for r in data]
with Path('research/results/official_results.csv').open('a+',newline='') as f:
 fcntl.flock(f,fcntl.LOCK_EX);f.seek(0)
 rows=list(csv.reader(f));exists=[r for r in rows if r[0]==tag]
 assert not exists or exists==rr
 if not exists:
  a=io.StringIO();csv.writer(a).writerows(rr);f.write(a.getvalue());f.flush()
with (D/('prior.tsv' if prior else 'official.tsv')).open('a+')as f:
 f.seek(0)
 if number not in f.read():print(number,name,total,ms,kb,digest,sep='\t',file=f)
print(name,number,total,max(int(r[1])for r in data))
