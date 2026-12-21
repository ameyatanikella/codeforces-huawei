import csv,statistics as st,collections
from pathlib import Path
allrows=[]
for z in ['cond25','gibbs25','flow25','frag25']:
 by=collections.defaultdict(dict)
 for r in csv.DictReader(open('bin/'+z+'/scores.csv')):
  by[r['file']][r['arm']]=float(r['points'])
 assert len(by)==25 and min(map(len,by.values()))==max(map(len,by.values()))
 a=[max(x.values())-(x['base']+x['repeat'])*.5 for x in by.values()]
 b=[max(x['base'],x['repeat'])-(x['base']+x['repeat'])*.5 for x in by.values()]
 print(z,len(next(iter(by.values()))),round(sum(a),5),round(sum(b),5))
 allrows.extend(a)
print('Best of recorded runs per 25',round(25*st.mean(allrows),5),round(2.5*st.stdev(allrows),5))
