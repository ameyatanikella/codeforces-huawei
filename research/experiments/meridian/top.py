from contest_score import shown
from panel import *
import hashlib
from decimal import Decimal as R,ROUND_HALF_UP
first='kagu seriema spoonbill dunlin manakin jacana auklet apexr1a mr14 mr07'.split()
f=Path('research/experiments/sparrow')
scores=defaultdict(dict)
for v,t,ms,mb,p in list(csv.reader(open('research/results/official_results.csv')))[1:]:
 scores[v.replace('_g23','')][int(t)]=float(p)
def total(q):
 return sum(shown(x) for x in q.values())
def source():
 ids={}
 for j in (f/'runs.tsv',D/'official.tsv'):
  for row in csv.reader(j.open(),delimiter='\t'):
   if len(row)>3:ids[row[1]]=row
 ref=[k for k,a in scores.items() if len(a)==25 and k in ids and total(a)>913 and k not in first]
 ref=[q for q in ref if 'repeat'not in q]
 print('Reference pool',len(ref))
 def merit(d):
  w=sum(q>1e-8 for q in d);l=sum(q<-1e-8 for q in d)
  return f'{w}/{l}/{25-w-l} {sum(d):+.3f} {sum(sorted(d)[:-2]):+.3f}'
 for k in first:
  row=ids[k]
  code=Path('versions/compact',k+'.cpp').read_bytes()
  assert hashlib.sha256(code).hexdigest()==row[-1]
  a=scores[k];assert total(a)==R(row[2])
  d=[q-st.median(scores[m][i]for m in ref)for i,q in a.items()]
  e=[q-.5*(scores['kagu'][i]+scores['kagu_repeat402987961'][i])for i,q in a.items()]
  print(k,row[0],total(a),merit(d),merit(e))
def archive():
 keys={v+'_min':v for v in first}
 keys.update({k:k for k in first})
 w=defaultdict(lambda:defaultdict(list)); cnt=defaultdict(list)
 for p in f.glob('*.csv'):
  with p.open(errors='replace')as h:
   if not h.readline().startswith('case,name,points,time,cost'):continue
   text=h.read()
   if not any(','+n+',' in text for n in keys):continue
   rows=defaultdict(dict)
   for r in csv.reader(text.splitlines()):
    if len(r)<8:continue
    c,n,a,t=r[:4]
    if n not in keys and not (n.startswith('v38_original') or n=='v36d'):continue
    if not a or not t:continue
    rows[c][keys.get(n,n)]=(float(a),float(t))
   for c,v in rows.items():
    for k in first:
     if k not in v:continue
     a,t=v[k];cnt[k].append(p.stem)
     for m in list(first)+['v38_original','v36d']:
      if m==k or m not in v:continue
      b,u=v[m]
      if t>1.25*u+.11 or u>1.25*t+.11 or min(t,u)<1.15:continue
      w[k][m].append((c,a-b,p.stem))
 for k in first:
  print(k,len(cnt[k]),len(set(cnt[k])),end=' ')
  for m,z in w[k].items():
   if len(z)<16:continue
   g=defaultdict(list)
   for c,v,p in z:g[c].append(v*25)
   y=[st.mean(q) for q in g.values()]
   print('%s:%d %+.3f(%.3f)'%(m,len(y),st.mean(y),st.stdev(y)/len(y)**.5),end=' ')
  print()
if __name__=='__main__':source();archive()
