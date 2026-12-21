"""Judge totals, comparisons vs repeated controls and external envelope."""
from contest_score import shown
import csv,collections,statistics as st
from decimal import Decimal as R,ROUND_HALF_UP
cases=collections.defaultdict(dict)
for v,i,t,m,x in list(csv.reader(open('research/results/official_results.csv')))[1:]:
 cases[v.removesuffix('_g23')][int(i)]=R(x)
cases={k:r for k,r in cases.items()if len(r)==25}
def given(x):return shown(x)
def val(q):return sum(map(given,q.values()))
def check(n):
 a=cases[n]
 print(n,val(a))
 for tag in ['kagu','kagu_repeat402987961','average','dunlin','seriema','apexr1a','mr14']:
  d=[v-(st.mean(cases[q][i]for q in ['kagu','kagu_repeat402987961'])if tag=='average'else cases[tag][i])for i,v in a.items()]
  print(tag,f'{sum(d):+.4f}',sum(v>0 for v in d),sum(v<0 for v in d),sum(v==0 for v in d), 'median',f'{st.median(d):+.5f}')
if __name__=='__main__':
 import sys
 for k in sys.argv[1:]:check(k)
 print('best of',len(cases),'runs',max(map(val,cases.values())),'bound',sum(given(max(q[i]for q in cases.values()))for i in range(1,26)))
