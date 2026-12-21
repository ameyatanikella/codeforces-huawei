"""Snapshot the two groups used to choose Spinnaker. Bound rather than assume OPT."""
from pathlib import Path
from collections import defaultdict
import csv,statistics as st,json,hashlib,math
d=Path(__file__).parent;b=Path('bin/stride')
def stats(data):
 avg=math.fsum(data)/len(data)
 return avg,math.sqrt(max(0,math.fsum(x*x for x in data)/len(data)-avg**2))
def inspect(folder,t,case,lowest):
 path=b/folder;file=path/(case['id']+'.in')
 raw=file.read_bytes();assert hashlib.sha256(raw).hexdigest()==case['sha']
 p=raw.split();n,base,budget=map(int,p[:3]);start=3+4*n
 ot=[int(p[4+4*i])for i in range(n)]
 pi=[int(p[5+4*i])for i in range(n)]
 po=[int(p[6+4*i])for i in range(n)]
 def cost(seq):
  ans=0;c=base
  for i in seq:ans+=pi[i]*c+po[i]*ot[i];c+=ot[i]
  return ans
 k=start+2*n*n;edges=int(p[k]);k+=1
 pred=[0]*n
 for i,j in zip(p[k:k+2*edges:2],p[k+1:k+2*edges:2]):pred[int(j)-1]|=1<<(int(i)-1)
 k+=2*edges;lo=list(map(int,p[k::2]));hi=list(map(int,p[k+1::2]))
 proof=(path/'witness'/(case['id']+'.out')).read_bytes()
 assert hashlib.sha256(proof).hexdigest()==case['witness_sha']
 order=[int(x)-1 for x in proof.split()]
 assert sorted(order)==list(range(n))
 used=0
 for ix,i in enumerate(order,1):
  assert lo[i]<=ix<=hi[i] and not pred[i]&~used
  todo=pred[i]
  while todo:
   v=todo&-todo;pred[i]|=pred[v.bit_length()-1];todo^=v
  used|=1<<i
 upper=cost(order)
 assert upper<=budget
 lower=sum(base*pi[i]+ot[i]*po[i]for i in range(n))
 for i in range(n):
  for j in range(i):
   a=ot[j]*pi[i];q=ot[i]*pi[j]
   if pred[i]>>j&1 or hi[j]<=lo[i]:lower+=a
   elif pred[j]>>i&1 or hi[i]<=lo[j]:lower+=q
   else:lower+=min(a,q)
 upper=min(upper,lowest)
 assert 0<lower<=upper<=budget
 s=start;r=s+n*n
 def matrix(k):return stats([float(x)for j,x in enumerate(p[k:k+n*n])if j%(n+1)])
 span=sorted(v-u+1 for u,v in zip(lo,hi))
 return [n,edges/n,span[n//10]/n,span[n//2]/n,span[min(n-1,n*9//10)]/n,*matrix(s),*matrix(r),budget/upper,budget/lower]
def main():
 allrows=defaultdict(list)
 for folder,t in [('lagoon50','distinct'),('creek50','creektest')]:
  c=defaultdict(list)
  for q in csv.DictReader((d/(t+'.csv')).open()):c[q['case']].append(int(q['cost']))
  for r in json.loads((d/(folder+'.json')).read_text())['cases']:
   allrows[r['profile']].append(inspect(folder,t,r,min(c[r['id']])))
 with(d/'model_families.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('profile N edges_per_agent window_p10 window_median window_p90 mean_gain sd_gain mean_risk sd_risk min_B_over_OPT max_B_over_OPT'.split())
  for key,g in sorted(allrows.items()):
   assert len(g)==4
   w.writerow([key,*[round(st.mean(v),6)for v in zip(*g)]])
 print(len(allrows),'profiles fully checked')
if __name__=='__main__':main()
