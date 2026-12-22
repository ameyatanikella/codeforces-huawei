"""Descriptive best-of-k. All k routes have to be found within the same five seconds to realize this."""
from common import *
from collections import defaultdict
from math import comb
def estimate(rows,k):
 # exact expectation for uniform subsets without replacement
 cols=list(zip(*rows))
 n=len(rows)
 return sum(sum(v*comb(i,k-1)/comb(n,k)for i,v in enumerate(sorted(c))if i>=k-1)for c in cols)
def version(t):
 return t.removesuffix('_g23')
def scores():
 data=defaultdict(dict)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  data[r['version']][int(r['test'])]=float(r['points'])
 return {version(t):[z[i]for i in range(1,26)]for t,z in data.items()if len(z)==25}
def frontier(rows):
 return list(map(max,zip(*rows)))
def newly(q,top):
 over=[x-y for x,y in zip(q,top)]
 return sum(x>1.e-7 for x in over),sum(max(0.,x)for x in over)
def main():
 a=scores(); allversions=sorted(a,key=lambda t:-sum(a[t]))
 core=[t for t in a if t.startswith('pathlk') and int(t[6:])>=26]
 for names in [allversions[:20],allversions[:100],core]:
  vals=[a[t]for t in names]
  print(len(names),names[:2],'random unordered subsets')
  print(' '.join('%d=%.4f'%(q,estimate(vals,q))for q in [1,2,3,4,6,8,12,16,20,25,32,64,100]if q<=len(vals)))
 old=[v for t,v in a.items()if not t.startswith('pathlk')]
 orig=frontier(old)
 print('start',len(old),sum(orig))
 for t in a:
  if not t.startswith('pathlk'):continue
  n,delta=newly(a[t],orig)
  if n:print(t,n,'%+.5f'%delta,end='   ')
  orig=frontier([orig,a[t]])
 print('\ncomplete',len(a),sum(orig))
 for t in ['pathlk47','pathlk61','pathlk66','pathlk68']:
  if t not in a:continue
  print(t,'vs archive excluding all PathLK',newly(a[t],frontier(old)))
if __name__=='__main__':main()
