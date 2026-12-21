"""Can observable features help choose the policy?
Hold out one entire generator. For the rest, first fit fixed policy
contrasts. Regress signed residuals on the input descriptors. Because
columns of the sign vector are independently randomized, their expected
cross terms vanish. Strong shrinkage keeps the result close to the fixed
rule. Never train on official scores or mix families across a split.
"""
from gradient_holdout import *
from regime import data,features
import csv
def instances(tags):
 facts={}
 for tag,folder in zip(study+reserve,panels):
  if tag not in tags:continue
  cases={r['case']for r in csv.DictReader((d/(tag+'.csv')).open())}
  assert len(cases)==25
  for case in cases:
   facts[tag,case[:3]]=data(folder,case)
 return facts
def residual_model(rows,facts,reg=7.):
 gkeys={k for k,x,*y in rows}
 beta=[v for v,e in fit(rows)]
 m=len(beta);n=len(features)
 design=[facts[h]for h in sorted(gkeys)]
 mu=list(map(st.mean,zip(*design)))
 sd=[max(1.e-6,st.pstdev(z))for z in zip(*design)]
 def featurize(k):
  return [max(-2.4,min(2.4,(u-a)/s))for u,a,s in zip(facts[k],mu,sd)]
 dev={k:featurize(k)for k in gkeys}
 xcols=list(zip(*(dev[r[0]]for r in rows)))
 cov=inverse(xcols,reg)
 cross=[[0.]*m for j in range(n)]
 for k,signs,raw,y,*_ in rows:
  diff=y-dot(signs,beta)
  for h,c in zip(dev[k],cross):
   v=diff*h
   for i,x in enumerate(signs):c[i]+=x*v
 A=[[dot(row,v) for v in zip(*cross)]for row in cov]
 def pick(k):
  h=featurize(k)
  return beta,[y+dot(col,h)for col,y in zip(zip(*A),beta)]
 return pick
def evaluate(train,test,facts):
 select=residual_model(train,facts)
 by=defaultdict(list)
 for k,x,raw,y,*_ in test:
  if abs(y)<1e-8:continue
  u,v=select(k);p=dot(u,x);q=dot(v,x)
  a=1 if p>=0 else -1;b0=1 if q>=0 else -1
  by[k].append((int(a*y>0),int(b0*y>0),a*raw,b0*raw,(b0-a)*raw,abs(a-b0)/2,(p-y)**2-(q-y)**2))
 return [list(map(st.mean,zip(*v)))for v in by.values()]
def report(rows):
 print('fractions correct fixed and conditional, signed raw advantage, difference, disagreement, squared error reduction')
 print(len(rows),'families')
 for op in (st.mean,lambda q:st.stdev(q)/len(q)**.5):
  print(' '.join('%+.4f'%op(q)for q in zip(*rows)))
def compare(tags):
 rows=load(tags);assert len(rows)==len(tags)*400
 facts=instances(tags)
 if all(t in tags for t in study+reserve):
  print('train on development, evaluate on reserved')
  report(evaluate([r for r in rows if r[0][0]in study],[r for r in rows if r[0][0]in reserve],facts))
 total=[]
 for t in tags:
  v=evaluate([r for r in rows if r[0][0]!=t],[r for r in rows if r[0][0]==t],facts)
  print('withheld',t, ' '.join('%+.3f'%st.mean(s) for s in zip(*v)))
  total.extend(v)
 report(total)
if __name__=='__main__':compare(sys.argv[1:]or study+reserve)
