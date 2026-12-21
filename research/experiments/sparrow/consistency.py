"""Separate repeatable version differences from sampling variation in
aggregate scores. This never uses the identity of a judge input to make
a solver decision. Partitions are random, using each case exactly once.
Compute the mean cross-test covariance as a fraction of total variance.
A negative estimate is evidence of uncertainty, not negative reliability.
"""
from pathlib import Path
import csv,math,statistics as st,random,sys
d=Path(__file__).parent
def receipts(n):
 order=[l.split()[:3]for l in (d/'runs.tsv').read_text().splitlines()][:n]
 a={}
 for sid,nm,tot in order:
  rows=list(csv.DictReader((d/(sid+'.csv')).open()))
  assert [int(r['test'])for r in rows]==list(range(1,26))
  a[nm]=[float(r['points']) for r in rows]
  assert abs(sum(a[nm])-float(tot))<.013
 return a
def frac(rows):
 v=st.variance(list(map(sum,rows)))
 r=sum(map(st.variance,zip(*rows)))
 return 1-r/v,v**.5,r**.5
def corr(x,y):
 return st.correlation(x,y)if max(x)>min(x)and max(y)>min(y)else 0.
def study(tag,rows,k=800):
 a=list(rows.values());n=len(a)
 f,sd,null=frac(a)
 rng=random.Random(811490)
 vv=[sum(h)for h in a]
 cols=list(map(list,zip(*a)))
 kk=0;cs=[];edges=[];rec=[];uplift=[]
 for _ in range(k):
  left=rng.sample(range(25),12)
  l=[sum(q[t]for t in left)for q in a]
  r=[v-w for v,w in zip(vv,l)]
  cs.append(corr(l,r))
  i=max(range(n),key=l.__getitem__)
  rec.append(i==max(range(n),key=r.__getitem__))
  uplift.append(25*(r[i]-sum(r)/n)/13)
  edges.append(25*(l[i]-sum(l)/n)/12)
  for col in cols:rng.shuffle(col)
  p=[sum(h)for h in zip(*cols)]
  m=sum(p)/n
  if sum((t-m)**2 for t in p)>=(n-1)*sd*sd:kk+=1
 print('%-16s n=%2d SD=%.4f null=%.4f agreement=%.3f perm_p=%.4f halves_r=%+.3f best_overlap=%.3f lead=%+.3f heldout=%+.3f'%(tag,n,sd,null,f,(1+kk)/(k+1),st.mean(cs),st.mean(rec),st.mean(edges),st.mean(uplift)))
def main(n=51):
 a=receipts(n)
 keys=list(a)
 for lab,start,end in [('all',0,n),('before Falcon',0,22),('Falcon onward',22,n),('recent 25',n-25,n),('Loon onward',36,n)]:
  study(lab,{k:a[k]for k in keys[start:end]})
 print('Conceptually identical baseline 913.059 / 913.222 / 912.915 sample SD %.3f'%st.stdev([913.059,913.222,912.915]))
if __name__=='__main__':main(*map(int,sys.argv[1:]))
