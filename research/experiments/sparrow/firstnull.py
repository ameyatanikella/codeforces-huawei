"""Shared within-experiment permutation. Statistic is the mean
advantage over choosing a sibling uniformly, not each individual pair."""
from firstlook import *
from itertools import permutations
def randomize(l,r,count=19999):
 a=order0();keys=list(a)
 perm=list(permutations(range(3)))
 mats=[]
 for j in range(l,r):
  tags=rows[j].split();u=keys[51+3*j:54+3*j]
  y=[a[k]for k in u]
  choices=[votes(u,t)[1]for t in ([tags[0]],[tags[1]],tags)]
  mats.append([[sum(y[p[i]]for i in S)/len(S)-st.mean(y)for v in choices for S in v.values()]for p in perm])
 def avg(mx):return [sum(v)/len(mx)for v in zip(*mx)]
 a=avg([t[0]for t in mats])
 rng=random.Random(7135383);cnt=[1]*len(a);hi=cnt.copy()
 for _ in range(count):
  z=avg([t[rng.randrange(6)]for t in mats]);bound=max(z)
  for i,x in enumerate(a):
   cnt[i]+=z[i]>=x-1.e-10;hi[i]+=bound>=x-1.e-10
 print('stage measure mean lift, one-sided p, max over 15 p, min and max after dropping one trio')
 for i,x in enumerate(a):
  vals=[(x*len(mats)-t[0][i])/(len(mats)-1)for t in mats]
  print('%-6s %-11s %+.4f %.4f %.4f %+.4f %+.4f'%(['first','second','both'][i//5],signals[i%5],x,cnt[i]/(count+1),hi[i]/(count+1),min(vals),max(vals)))
if __name__=='__main__':randomize(*map(int,sys.argv[1:]))
