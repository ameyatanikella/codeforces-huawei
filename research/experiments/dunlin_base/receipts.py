"""New branch. Document every protocol directly against Dunlin by test number."""
from lab import *
from decimal import Decimal as D
sys.path.insert(0,'research/experiments/sparrow')
from reported import tally
ledger=Path('research/results/official_results.csv')
def record(n,idx,score,values):
 assert re.fullmatch(r'[a-z0-9]+',n) and re.fullmatch(r'[0-9]{9}',idx)
 base()
 fields=[s.split(',')for s in values]
 assert len(fields)==25 and all(len(r)==4 and int(r[0])==i+1 for i,r in enumerate(fields))
 rows=list(csv.DictReader(ledger.open()))
 ctrl=sorted([r for r in rows if r['version']=='dunlin_g23'],key=lambda r:int(r['test']))
 assert [int(r['test'])for r in ctrl]==list(range(1,26))
 ref=[D(r['points'])for r in ctrl]
 tally(ref,'913.965')
 total=tally([r[3]for r in fields],score)
 a=[D(r[3])-t for r,t in zip(fields,ref)]
 src=root/'versions/compact'/(n+'.cpp')
 assert digest(src)==digest(g/(n+'.cpp')) and src.stat().st_size+src.read_bytes().count(b'\n')<=65536
 path=f/(idx+'.csv')
 assert not path.exists() and not any(r['version']==n+'_g23' for r in rows)
 with path.open('x')as dst:
  w=csv.writer(dst);w.writerow('test time_ms mem_mb points dunlin difference'.split())
  for i,x in enumerate(fields):w.writerow([*x,ref[i],a[i]])
 with ledger.open('a',newline='')as dst:csv.writer(dst).writerows([[n+'_g23',*x]for x in fields])
 with (f/'official.tsv').open('a')as dst:
  print(idx,n,total,max(int(r[1])for r in fields),max(int(r[2])for r in fields),digest(src),sep='\t',file=dst)
 print(n,idx,total,'vs 913.965',total-D('913.965'),sum(t>0 for t in a),sum(t<0 for t in a),sum(t==0 for t in a),'without best/worst',round(sum(a)-max(a),4),round(sum(a)-min(a),4))
if __name__=='__main__':
 n,idx,score=sys.argv[1:]
 record(n,idx,score,sys.stdin.read().split())
