"""Append a published candidate's ordered 25-test verdict to the two ledgers."""
from build import *
import csv,hashlib,re,math,statistics
def record(name,sid,display,protocol):
 assert sid.isdigit() and len(sid)>=8
 rows=[x.strip().split(',') for x in protocol.strip().split()]
 assert len(rows)==25
 assert all(len(r)==3 and int(r[0])<=5000 and 0<int(r[1])<=256 and 0<float(r[2])<=100 for r in rows)
 score=sum(float(r[2]) for r in rows)
 assert abs(float(display)-score)<.014,(display,score)
 raw=Path('versions/compact',name+'.cpp').read_bytes()
 dh=hashlib.sha256(raw).hexdigest()
 ledger=Path('research/results/official_results.csv')
 summaries=D/'runs.tsv'
 assert not any(r['version']==name for r in csv.DictReader(ledger.open())),name
 if summaries.exists():assert sid not in summaries.read_text()
 with ledger.open('a',newline='')as f:
  csv.writer(f,lineterminator='\n').writerows([[name,i,*r] for i,r in enumerate(rows,1)])
 with summaries.open('a')as f:
  w=csv.writer(f,delimiter='\t',lineterminator='\n')
  if f.tell()==0:w.writerow(['version','id','displayed','sum','peak_ms','peak_MiB','sha256'])
  w.writerow([name,sid,display,'%.10f'%score,max(int(r[0])for r in rows),max(int(r[1])for r in rows),dh])
 print(summaries.read_text().splitlines()[-1])
if __name__=='__main__':record(*sys.argv[1:],sys.stdin.read())
