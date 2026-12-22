"""Stratify factorial estimates by physical speed and case. Never infer
a solver-specific delay from its own score. Calibration in this file is
retrospective and for diagnostic purposes only."""
from common import *
from collections import defaultdict
from itertools import combinations
from bisect import bisect_left,bisect_right
from interact import dimensions
def observed(tag):
 y=[]
 for p in (g/tag).glob('*.log'):
  if not '_lkmix:'in p.name and not '_lkcarrier:'in p.name:continue
  u=p.read_text().split()
  if not u:continue
  y.append((p.stat().st_mtime,float(u[1 if tag=='lkmix_a'else 2])/1e6))
 y.sort()
 x=[a for a,b in y]
 pace=[list(map(float,t.split()))for t in (j/'pace_a.txt').read_text().splitlines()]
 ts=[a for a,_,_ in pace]
 def find(c,n):
  end=(g/tag/(c+'_'+n+'.log')).stat().st_mtime
  p=bisect_left(ts,end-2.75);q=bisect_right(ts,end-.3)
  if q-p>=6:return int(st.median(a[1]for a in pace[p:q])<2.85),True
  p=max(0,bisect_left(x,end)-10);q=min(len(y),p+20)
  return int(st.median(b for a,b in y[p:q])>5.45),False
 return find
def effects(tag='lkmix_a'):
 data=read([tag]);find=observed(tag)
 methods=[(mask,name)for mask,name in dimensions.items()]
 methods+=[(a+b,dimensions[a]+' x '+dimensions[b])for a,b in combinations(dimensions,2)]
 features={};measured=0;total=0
 for (_,c),r in data.items():
  rows=defaultdict(list)
  for name,x in r.items():
   if not name.startswith('lkmix:'):continue
   l=int(name.split(':')[1]);index,calibrated=find(c,name)
   rows[index].append((l,float(x['points'])))
   measured+=calibrated;total+=1
  features[c]=rows
 print('records with external probe',measured,'total',total)
 for a,m in methods:
  vals=[]
  for mode in ((0,1),(1,),(0,)):
   result=[]
   for c,r in features.items():
    num=tot=0.
    for k in mode:
     low,high=[ [v for l,v in r[k]if ((a.bit_count()-(l&a).bit_count())%2==0)==side] for side in [False,True] ]
     if not low or not high:continue
     q=len(low)*len(high)/(len(low)+len(high))
     num+=25*(st.mean(high)-st.mean(low))*q;tot+=q
    if tot:result.append((num,tot))
   if len(result)<2:vals.append((0.,0.));continue
   d=sum(w for n,w in result);mu=sum(n for n,w in result)/d
   se=math.sqrt(sum((n-w*mu)**2 for n,w in result)*len(result)/(len(result)-1))/d
   vals.append((mu,se))
  print('%32s'%m,*['%+.3f (%.3f)'%v for v in vals])
if __name__=='__main__':effects()
