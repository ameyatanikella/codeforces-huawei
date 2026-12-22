from common import *
from collections import defaultdict
from decimal import Decimal as D,ROUND_HALF_UP
def summarize():
 g=defaultdict(dict)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  k=int(r['test'])
  assert k not in g[r['version']],(r['version'],k)
  g[r['version']][k]=D(r['points'])
 q=sorted([(sum(a.values()),n,[a[i]for i in range(1,26)])for n,a in g.items() if set(a)==set(range(1,26))],reverse=True)
 print('complete',len(q),'positive on all',sum(min(x)>0 for t,n,x in q),'total groups',len(g))
 for k in [1,5,25,100,len(q)]:
  a=list(zip(*[x for t,n,x in q[:k]]))
  m=list(map(max,a))
  print(k,'upper envelope',sum(m),'sum rounded',sum(v.quantize(D('.001'),rounding=ROUND_HALF_UP)for v in m),'distinct sources needed ignoring ties',len({x.index(max(x))for x in a}))
 p={n:v for _,n,v in q}
 print('avg reruns delta to envelope, raw total points')
 v=[sum(row)/len(row)for row in zip(*(p[n+'_g23']for n in ('dunlin','dunlin00a','spoonbill','spoonbillb')))]
 d=[a-b for a,b in zip(m,v)]
 print('overall',round(sum(d),4),'largest single',round(max(d),4),'top 3',round(sum(sorted(d)[-3:]),4),'positive count',sum(x>D('.00001')for x in d))
if __name__=='__main__':summarize()
