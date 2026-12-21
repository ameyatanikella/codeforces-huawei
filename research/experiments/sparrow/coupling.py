"""Paired point changes for each component.
Every comparison is between the same cases and times, averaging pairs
of repeats after applying the decomposition individually."""
from resample import *
from release_pairs import compare_pair
def analyze(tags):
 keys=list(order0())[22:63];scores=order0()
 g=fields(tags,keys,True)
 cols=[]
 for k in keys:
  data=[compare_pair(v[k],v['dunlin'])for a in g.values()for v in a]
  cols.append([k,*map(st.mean,zip(*data)),scores[k]-scores['dunlin']])
 for h in [cols[:28],cols[-12:],cols]:
  labels,n,c,r,q,j=zip(*h)
  print('N',len(h),'SD score bill risk quality judge',*[round(st.stdev(x),3)for x in [n,c,r,q,j]])
  print('bill r     risk quality local official',*[round(corr(c,x),3)for x in [r,q,n,j]])
  print('bill slope risk quality local official',*[round(st.covariance(c,x)/st.variance(c),3)for x in [r,q,n,j]])
  by=sorted(h,key=lambda v:v[2]);k=max(2,len(h)//4)
  print('cheap',','.join(x[0]for x in by[-k:]),'costly',','.join(x[0]for x in by[:k]))
  print('diff',*[round(st.mean(a[-k:])-st.mean(a[:k]),3)for a in list(zip(*by))[1:]])
if __name__=='__main__':analyze('bondC bondL observeL observeM'.split()+sys.argv[1:])
