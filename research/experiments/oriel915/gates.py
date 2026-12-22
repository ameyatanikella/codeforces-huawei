"""Require complete, valid, separate full-time comparisons before any upload."""
from bench import *
from reliability import report
import math
def verify(tags,variant,threshold=0.27):
 names=['kagu','dunlin',variant]
 by=collections.defaultdict(lambda:collections.defaultdict(list))
 n=0
 for tag in tags:
  rows=list(csv.DictReader((D/(tag+'.csv')).open()))
  for r in rows:
   assert r['status']=='OK' and 0.<float(r['score'])<101,r
   a=r['arm'].split(':r')[0]
   if a not in names:continue
   k=r['case'];by[k][a].append(float(r['score']))
   n+=1
 assert all(all(v[a]for a in names)for k,v in by.items()) and len(by)>=100
 print(len(by),'distinct cases',n,'valid runs')
 report(tags,[variant])
 eligible=True
 for a in names[:2]:
  gaps={k:25*(st.mean(v[variant])-st.mean(v[a]))for k,v in by.items()}
  mean=st.mean(gaps.values())
  large=[v for k,v in gaps.items()if int(k.rsplit('_N',1)[-1])>=400]
  score=st.mean(large)
  eligible &= mean>threshold and (score>0 and len(large)>=25)
  print('versus',a,'unrounded',mean,'large',score)
 print('Over threshold with positive large cases',eligible)
 return eligible
if __name__=='__main__':verify(sys.argv[1].split(','),sys.argv[2])
