"""Report the official and local deltas to the same verified result.
Generated profiles have equal weights, even when reused many times.
Official scores and tests are used for reporting only.
"""
from transfer import complete
from leader import results,triplet,d,values
from collections import defaultdict
from decimal import Decimal as D
from statistics import mean,stdev
from math import sqrt
import csv
def compare():
 scores=results()+[(D('913.059'),'spinnaker','402766482')]
 best,name,run=scores[0]
 local=defaultdict(lambda:defaultdict(list))
 for group,compare0 in complete():
  if name not in compare0:continue
  for label,x in compare0.items():local[label][group].append(x-compare0[name])
 detail=[]
 for points,label,sid in sorted(scores,reverse=True):
  if label=='spinnaker':
   with (d.parents[1]/'results'/'official_results.csv').open()as f:
    old=[D(x['points'])for x in csv.DictReader(f)if x['version']=='spinnaker_g23']
   current=values(run);assert len(old)==len(current)==25
   w,l,t=[sum(f(x,y)for x,y in zip(old,current))for f in (D.__gt__,D.__lt__,D.__eq__)]
  else:w,l,t=triplet(sid,run)
  sample=local.get(label,{})
  data=[mean(g)for g in sample.values()]
  row=[label,sid,str(points),str(points-best),w,l,t,len(data),sum(map(len,sample.values()))]
  if len(data)>=2:row+=['%+.4f'%mean(data),'%.4f'%(stdev(data)/sqrt(len(data))),sum(y>1.e-7 for y in data),sum(y< -1.e-7 for y in data)]
  else:row+=['','','','']
  detail.append(row)
 head=['version','submission','points','vs_'+name,'wins','losses','ties','local_families','case_comparisons','local_vs_'+name,'family_SE','positive','negative']
 with (d/'matched.csv').open('w')as f:
  writer=csv.writer(f);writer.writerow(head);writer.writerows(detail)
 print('Using',name,best,'as primary. Official difference, local difference, SE and paired families')
 for label,_,_,gap,*other in detail:
  if other[-4]!='':print('%-14s %+.3f %9s %7s %d'%(label,float(gap),other[-4],other[-3],other[3]))
if __name__=='__main__':compare()
