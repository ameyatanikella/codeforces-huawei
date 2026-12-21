from pathlib import Path
from collections import defaultdict
from four import seeds
from compare_seeds import rows
import csv,statistics as st
d=Path(__file__).parent
def combo(tag,pair,A,B):
 details=defaultdict(list)
 for m in pair:
  a=rows(m)
  for f in sorted({j for j,k in a[A]}):
   u,v=[[a[n][f,j]for j in seeds]for n in [A,B]]
   assert min(u+v)>0
   details[f[:3]].append([st.mean(u),st.mean(v),min(u),min(v),*[b-c for b,c in zip(u,v)]])
 with (d/(tag+'_details.csv')).open('w',newline='')as h:
  w=csv.writer(h);w.writerow(['profile','mean_'+A,'mean_'+B,'min_'+A,'min_'+B,*seeds])
  allrows=[]
  for f,g in sorted(details.items()):
   v=list(map(st.mean,zip(*g)));w.writerow([f,*v]);allrows.append(v)
  total=list(map(sum,zip(*allrows)))
 print(tag,A,B,'means and minima',*[round(v,5)for v in total[:4]])
combo('common',['link1','link2','extension'],'hawser','eddy')
combo('disagreement',['distinct','creektest'],'spinnaker','eddy')
