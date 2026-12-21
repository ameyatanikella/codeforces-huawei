from pathlib import Path
import csv
from counts import show
from collections import defaultdict
def read(name):
 r=list(csv.DictReader(open(name)))
 assert all(t['valid']=='1' for t in r)
 d=defaultdict(dict)
 for t in r:
  i=int(t['file'].split('_')[1])
  d[i][t['arm']]=float(t['points'])
 return [d[i]['v28d']-d[i]['v27b']for i in range(1,26)]
a,b=read('standard_d.csv'),read('held_d.csv')
show('v28d paired changes across two pools',[(x+y)/2 for x,y in zip(a,b)],[0]*25)
