from common import *
from decimal import Decimal as D
sys.path.insert(0,'research/experiments/sparrow')
from reported import tally
def analyze(raw):
 idx,total,*rows=raw.split()
 h=[v.split(',')for v in rows]
 assert all(len(r)==4 and int(r[0])==i+1 for i,r in enumerate(h))and len(h)==25
 actual=tally([r[3]for r in h],total)
 a=[D(r[3])for r in h]
 print(idx,actual,'vs all Dunlin and Spoonbill references. W L T raw difference, test #23, remaining 24, mean without best/worst normalized to 25')
 b=list(csv.DictReader((f/'comparison.csv').open()))
 for name in ['dunlin','spoonbill','dunlin00a','spoonbillb','pathlk01']:
  x=[y-D(r[name])for y,r in zip(a,b)]
  print(name,sum(v>0 for v in x),sum(v<0 for v in x),sum(v==0 for v in x),*['%+.5f'%v for v in [sum(x),x[22],sum(x)-x[22],sum(sorted(x)[1:-1])*25/23]])
 ref=[(D(r['dunlin'])+D(r['spoonbill'])+D(r['dunlin00a'])+D(r['spoonbillb']))/4 for r in b]
 d=[x-y for x,y in zip(a,ref)]
 print('mean reference:','%+.5f'%sum(d), 'diff less 23','%+.5f'%(sum(d)-d[22]),'median','%+.5f'%st.median(d))
 p=k/(idx+'.csv')
 if not p.exists():
  with p.open('x')as file:
   w=csv.writer(file);w.writerow('test time_ms mem_mb points reference delta'.split())
   for i,row in enumerate(h):w.writerow([*row,ref[i],d[i]])
if __name__=='__main__':analyze(sys.stdin.read())
