from pathlib import Path
import csv,hashlib,decimal
d=Path(__file__).parent
def check(file):
 x=file.read_bytes()
 size=len(x)+x.count(b'\n')-x.count(b'\r\n')
 assert size<=65536
 return size,hashlib.sha256(x).hexdigest()
versions=[('tempo',402752446,'913.070','463b5191d0b2a78a8560ad1b34f0f515c1b2b68dcf3dd1801c72d02ad5a05dae'),('eddy',402761932,'913.029','bcdb5e7ffea8c5e548eb3d5e6280741cc0a8205dc9d1a395e0dccfe48eff6e77'),('rime',402762088,'912.939','4513e76c5244fa1564347531f9548b87d199b707d68dd8141c4f990d43f5f45f'),('fjord',402762565,'912.940','34e085eb8e58d18c2c221e7bf29730b2fe4f47761a9a54d68ca8f738bc92985e'),('canal',402763139,'912.832','f184df9d624859a0a7ee54a2fbc53f14fa54e8a273264af0a1751347f0491f7a'),('tidal',402763712,'912.984','b78252bbd5ed3e70ba07f54af5d61f3ef60a1c7357f1474f2bca53bd52aaf2ef')]
ledger=list(csv.DictReader(Path('research/results/official_results.csv').open()))
with (d/'releases.csv').open('w',newline='')as f:
 w=csv.writer(f)
 w.writerow('version submission points max_ms max_mb crlf_size source sha256'.split())
 for name,sid,shown,expected in versions:
  file=d/'tempo_402752446.cpp' if name=='tempo' else Path('versions/compact')/(name+'.cpp')
  size,key=check(file);assert key==expected
  r=[v for v in ledger if v['version']==name+'_g23']
  assert len(r)==25 and [int(v['test'])for v in r]==list(range(1,26))
  peak=max(int(v['time_ms'])for v in r)
  mem=max(int(v['mem_mb'])for v in r)
  assert peak<=5000 and mem<=256
  assert all(decimal.Decimal(v['points'])>0 for v in r)
  assert sum(round(decimal.Decimal(v['points']),3)for v in r)==decimal.Decimal(shown)
  w.writerow([name,'https://codeforces.com/contest/2291/submission/'+str(sid),shown,peak,mem,size,file,key])
  print(name,shown,peak,mem,size)
