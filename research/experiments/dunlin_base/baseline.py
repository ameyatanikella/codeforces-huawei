"""Spoonbill joins Dunlin as a control. Keep the compact source identical to the pasted copy."""
from lab import *
from receipts import ledger,tally
from decimal import Decimal
pasted=Path('/Users/ameya/.codex/attachments/a827f177-9803-4427-a892-667a30144973/Pasted text.txt')
def verify():
 ref=root/'versions/compact/spoonbill.cpp'
 assert digest(ref)=='71c3108eb1beb36675f47afa3b1c0b86b3e6f68818e88623033995f4301ba6bd'
 assert ref.read_bytes()==pasted.read_bytes()
 p=new('spoonbill',ref.read_text())
 assert p.read_bytes()==ref.read_bytes()
 return p
def judge():
 records=list(csv.DictReader(ledger.open()))
 refs0=[('dunlin','913.965'),('spoonbill','913.981')]+[(a[1],a[2])for a in csv.reader((f/'official.tsv').open(),delimiter='\t')]
 vals={};scores={}
 for n,total in refs0:
  r=sorted([x for x in records if x['version']==n+'_g23'],key=lambda a:int(a['test']))
  assert [int(x['test'])for x in r]==list(range(1,26))
  vals[n]=[Decimal(x['points'])for x in r]
  scores[n]=tally(vals[n],total)
 def diff(n,y):
  d=[float(a-b)for a,b in zip(vals[n],vals[y])]
  return '%+.3f %d/%d/%d raw %+.4f se %.3f'%(scores[n]-scores[y],sum(x>0 for x in d),sum(x<0 for x in d),d.count(0),sum(d),5*st.stdev(d))
 print('vs Spoonbill and vs Dunlin (displayed delta, win/loss/tie, raw sum and SE)')
 for n in vals:print(n,scores[n],diff(n,'spoonbill'),diff(n,'dunlin'))
 with (f/'comparison.csv').open('w')as w:
  out=csv.writer(w);out.writerow(['test']+list(vals))
  for j in range(25):out.writerow([j+1]+[x[j]for x in vals.values()])
def contrast(tags,arms):
 data=read(tags)
 print('local on',len(data),'inputs. Means scaled to 25 tests, SE by input family')
 for n in arms:
  print(n,end=' ')
  for ctrl in ['dunlin','dunlin~','spoonbill']+(['spoonbill~']if 'spoonbill~'in next(iter(data.values()))else[]):
   pairs={}
   for (k,c),r in data.items():
    pairs.setdefault(r[n]['family'],[]).append(25*(float(r[n]['points'])-float(r[ctrl]['points'])))
   v=[st.mean(a)for a in pairs.values()];q=sum(pairs.values(),[])
   print('%s %+.3f (%.3f) %d/%d/%d'%(ctrl,st.mean(v),st.stdev(v)/math.sqrt(len(v)),sum(x>1e-8 for x in q),sum(x< -1e-8 for x in q),sum(abs(x)<=1e-8 for x in q)),end=' ')
  print(flush=True)
if __name__=='__main__':
 if len(sys.argv)>1 and sys.argv[1]=='judge':judge();quit()
 verify();compile_all('spoonbill','dunlin00a')
 assert 'spoonbill'in refs
 for k,panel in enumerate(['seven','eight']):
  arms=['spoonbill~','dunlin04','dunlin05']
  name='matched'+str(k)
  trial(name,panel,1,arms,3.4)
  contrast(['matched'+str(i)for i in range(k+1)],['spoonbill','spoonbill~','dunlin04','dunlin05'])
