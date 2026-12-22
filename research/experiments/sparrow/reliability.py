"""A split of the real tests estimates how much of the relative
standing of these releases repeats on different official cases.
No mapping of generated inputs to contest test numbers."""
from external_replay import entries
from scale_tools import *
from scale_check import write_table
import random
def matrix():
 a=defaultdict(dict)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  k=r['version'];j=int(r['test']);s=float(r['points'])
  if j in a[k]:assert a[k][j]==s
  a[k][j]=s
 return {k:[q[i]for i in range(1,26)]for k,q in a.items()if set(q)==set(range(1,26))}
def expression(y,keys):
 rng=random.Random(895703)
 data=[y[k]for k in keys];sum0=list(map(sum,data))
 v=st.variance(sum0);m=sum(st.variance(w)for w in zip(*data))
 rho=[];best=[];single=[]
 for _ in range(1500):
  ids=rng.sample(range(25),12)
  a=[sum(r[j]for j in ids)for r in data]
  b=[t-p for t,p in zip(sum0,a)]
  rho.append(st.correlation(a,b))
  order=sorted(range(len(keys)),key=lambda i:a[i],reverse=True)
  k=(len(order)+3)//4
  single.append((b[order[0]]-st.mean(b))*25/13)
  best.append((st.mean(b[j]for j in order[:k])-st.mean(b))*25/13)
 return dict(receipts=len(keys),total_sd=v**.5,independent_case_sd=m**.5,split_r=st.mean(rho),selected_top_25=st.mean(best),selected_first=st.mean(single))
def compare():
 y=matrix();extra=entries()
 groups={'initial_22':names[:22],'dev':dev,'validation':val,'recent_24':end,'recent_27':names[90:117],'all_117':names[:117]}
 selections={k:[n+'_g23'for n in v]for k,v in groups.items()}
 selections['external_31']=[t['tag']for t in extra.values()]
 selections['meridian_24']=[v['tag']for v in extra.values()if v['family']=='meridian']
 out=[]
 print('group N total SD summed independent SD split-r top-quarter winner')
 for k,opts in selections.items():
  stats=expression(y,opts)
  print(k,*(round(v,3)for v in stats.values()))
  out.append(dict(cohort=k,**stats))
 write_table('reliability.csv',out)
 for k,h in [('kagu_g23','kagu_repeat402987961_g23'),('grosbeak_g23','grosbeak_repeat402982333_g23'),('v38_original_g23','v38_original_g23_r2')]:
  deltas=[x-u for x,u in zip(y[k],y[h])]
  print(k,'raw difference, scale estimated from case disagreements',round(sum(deltas),4),round(math.sqrt(sum(p*p for p in deltas)*.5),4))
if __name__=='__main__':compare()
