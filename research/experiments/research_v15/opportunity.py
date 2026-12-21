"""Available edge diversity and the value of component selection on four parents."""
from pathlib import Path
import csv,math,statistics as st,collections
def load(path):
 lines=path.read_text().splitlines()
 n,L,B=map(int,lines[0].split())
 Q=0;O=[0];pin=[0];pout=[0]
 for i in range(1,n+1):
  q,o,u,v=lines[i].split()
  Q+=float(q);O.append(int(o));pin.append(int(u));pout.append(int(v))
 S=[list(map(float,l.split())) for l in lines[n+1:2*n+1]]
 R=[list(map(float,l.split())) for l in lines[2*n+1:3*n+1]]
 res=[];links=[]
 for seed in range(201,206):
  p=list(map(int,Path('solutions/'+path.stem+'_'+str(seed)).read_text().split()))
  c=0;l=L
  for i in p:c+=pin[i]*l+O[i]*pout[i];l+=O[i]
  edges=set(zip(p,p[1:]));links.append(edges)
  G=sum(S[i-1][j-1] for i,j in edges);E=sum(R[i-1][j-1] for i,j in edges)
  vals=(math.log((Q+G)/(Q+100*(n-1))),-.002*E,-c/B)
  pts=100*math.exp(sum(vals))
  assert abs(ref[(path.stem,seed)]-pts)<1.e-7
  res.append((pts,vals))
 base,vec=max(res[:4])
 ideal=tuple(map(max,zip(*(x[1] for x in res[:4]))))
 missing=len(links[-1]-set.union(*links[:4]))
 return [path.stem,n,base,res[-1][0],100*math.exp(sum(ideal)),100*math.exp(max(v[0]+v[1] for s,v in res[:4])+ideal[2]),missing,missing/(n-1),*[x-y for x,y in zip(ideal,vec)]]
ref={(r['instance'],int(r['seed'])):float(r['points']) for r in csv.DictReader(open('parents.csv'))}
rows=[load(p) for p in sorted(Path('dev').glob('*/*.in'))]
with open('opportunity.csv','w') as f:
 w=csv.writer(f);w.writerow('id n best_of_four one_full independent_terms joint_arc_plus_cost different fraction gap_log_gain gap_minus_risk gap_minus_cost'.split());w.writerows(rows)
for fam in ['h','f','']:
 d=[r for r in rows if r[0].startswith(fam)]
 print(fam,len(d),'per 2s vs best4, ideal/4, arc+cost/4, ideal/2s, arc+cost/2s',*[100*(sum(r[i] for r in d)/sum(r[j] for r in d)-1) for i,j in [(3,2),(4,2),(5,2),(4,3),(5,3)]],'median novel',st.median(r[7] for r in d), 'mean gaps',*[st.mean(r[i] for r in d) for i in (8,9,10)])
