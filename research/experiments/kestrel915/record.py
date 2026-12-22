"""Append one verified 25-test judgement protocol, preserving earlier rows."""
from pathlib import Path
import sys,csv,hashlib,fcntl,io
d=Path(__file__).parent
name,number,total,ms,kb=sys.argv[1:]
raw=Path('versions/compact',name+'.cpp').read_bytes()
digest=hashlib.sha256(raw).hexdigest()
assert any(r[0]==name and r[-1]==digest for r in csv.reader((d/'smoke.tsv').open(),delimiter='\t'))
new=[r.split(',')for r in sys.stdin.read().strip().split()]
assert [int(r[0])for r in new]==list(range(1,26)) and all(len(r)==4 for r in new)
assert abs(sum(float(r[-1])for r in new)-float(total))<.013
assert int(ms)==max(int(r[1])for r in new)
tag=name+'_g23'
rr=[[tag]+r for r in new]
p=Path('research/results/official_results.csv')
with p.open('a+',newline='') as f:
 fcntl.flock(f,fcntl.LOCK_EX);f.seek(0)
 rows=list(csv.reader(f));exists=[r for r in rows if r[0]==tag]
 assert not exists or exists==rr
 if not exists:
  a=io.StringIO();csv.writer(a).writerows(rr);f.write(a.getvalue());f.flush()
with (d/'official.tsv').open('a+')as f:
 f.seek(0)
 if number not in f.read():print(number,name,total,ms,kb,digest,sep='\t',file=f)
print(name,number,total,max(int(r[1])for r in new))
