from pathlib import Path
import csv,sys,hashlib
from decimal import Decimal,ROUND_HALF_UP
from leader import results,values
from reported import tally
name,sid,*shown=sys.argv[1:]
d=Path(__file__).parent
key=name+'_g23'
src=Path('versions/compact')/(name+'.cpp')
data=[s.split(',') for s in sys.stdin.read().split()]
assert len(data)==25 and all(len(r)==4 and int(r[0])==i+1 for i,r in enumerate(data))
ledger=Path('research/results/official_results.csv')
rows=list(csv.DictReader(ledger.open()))
old=sorted((r for r in rows if r['version']=='spinnaker_g23'),key=lambda r:int(r['test']))
assert [int(r['test'])for r in old]==list(range(1,26))
ref=[Decimal(r['points'])for r in old]
prior,leader,receipt=next(t for t in results() if t[2]!=sid)
baseline=values(receipt)
assert len(baseline)==len(ref)==25
score=tally((r[3]for r in data),*shown)
path=d/(sid+'.csv')
if not path.exists():
 with path.open('x') as f:
  w=csv.writer(f);w.writerow(['version','test','time_ms','mem_mb','points','vs_spinnaker','prior_best','prior_receipt','prior_points','vs_prior_best'])
  for i,r in enumerate(data):w.writerow([key,*r,Decimal(r[3])-ref[i],leader,receipt,baseline[i],Decimal(r[3])-baseline[i]])
 with (d/'runs.tsv').open('a') as f:print(sid,name,score,max(int(r[1]) for r in data),max(int(r[2])for r in data),hashlib.sha256(src.read_bytes()).hexdigest(),sep='\t',file=f)
if not any(r['version']==key for r in rows):
 with ledger.open('a',newline='')as f:
  w=csv.writer(f);w.writerows([[key,*r]for r in data])
print(name,sid,score,'vs',leader,prior,'%+.3f'%(score-prior),'W/L',sum(Decimal(r[3])>baseline[i] for i,r in enumerate(data)),sum(Decimal(r[3])<baseline[i] for i,r in enumerate(data)))
