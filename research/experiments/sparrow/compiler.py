"""Log an additional compiler version or repeated judge run, separately."""
from pathlib import Path
from decimal import Decimal as D
from statistics import mean,stdev
from leader import *
from reported import tally
import sys,hashlib
d=Path(__file__).parent
catalog=d/'compilers.tsv'
def add(name,mode,sid,display,fprint):
 assert mode in ('g20','g23')
 body=Path('versions/compact',name+'.cpp').read_bytes()
 h=0
 for a in b''.join(body.split()):h=(h*31+a)&0xffffffff
 assert int(fprint)==h
 primary=next(x for x in results() if x[1]==name)
 rows=[line.split(',')for line in sys.stdin.read().split()]
 assert len(rows)==25 and all(len(r)==4 and int(r[0])==i+1 for i,r in enumerate(rows))
 score=tally([r[3]for r in rows],display)
 key=name+'_'+mode
 ledger=Path('research/results/official_results.csv')
 full=list(csv.DictReader(ledger.open()))
 if any(q['version']==key for q in full):key+='_'+sid
 assert not any(q['version']==key for q in full)
 source=hashlib.sha256(body).hexdigest()
 baseline=values(primary[2])
 raw=d/(sid+'.csv')
 with raw.open('x')as f:
  w=csv.writer(f);w.writerow(['version','test','time_ms','mem_mb','points','reference','vs_reference'])
  for i,r in enumerate(rows):w.writerow([key,*r,primary[2],D(r[3])-baseline[i]])
 with ledger.open('a',newline='')as f:
  w=csv.writer(f);w.writerows([[key,*r]for r in rows])
 with catalog.open('a')as f:
  print(sid,name,mode,key,score,max(int(r[1])for r in rows),max(int(r[2])for r in rows),source,primary[2],sep='\t',file=f)
def checklist():
 if not catalog.exists():return
 with Path('research/results/official_results.csv').open()as f:ledger=list(csv.DictReader(f))
 for text in catalog.read_text().splitlines():
  sid,name,mode,key,score,ms,mb,h,ref=text.split()
  body=Path('versions/compact',name+'.cpp').read_bytes()
  assert hashlib.sha256(body).hexdigest()==h
  rows=[a for a in ledger if a['version']==key]
  raw=list(csv.DictReader((d/(sid+'.csv')).open()))
  assert len(rows)==len(raw)==25 and all(all(u[q]==v[q]for q in u)for u,v in zip(rows,raw))
  value=tally(values(sid),score)
  assert int(ms)==max(int(r['time_ms'])for r in raw)<5000
  assert int(mb)==max(int(r['mem_mb'])for r in raw)<256
  original=next(s for s,n,t in results()if t==ref and n==name)
  yield (value,key,sid,ms,mb,ref,value-original,triplet(sid,ref))
if __name__=='__main__':
 if sys.argv[1:]:add(*sys.argv[1:])
 for value,key,sid,ms,mb,ref,delta,count in checklist():
  best,leader,top=results()[0]
  print(key,sid,value,ms,mb,'vs same source',ref,delta,count,'vs',leader,value-best,triplet(sid,top))
  diff=[25*float(a-b)for a,b in zip(values(sid),values(ref))]
  print('raw gap',mean(diff),'paired SE',stdev(diff)/5,'abs avg',mean(map(abs,diff)))
