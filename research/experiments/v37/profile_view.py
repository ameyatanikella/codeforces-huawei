import json,statistics as st,csv
from collections import defaultdict
rates=defaultdict(list)
for x in csv.DictReader(open('../../results/v36d/local_comparisons.csv')):
 if x['arm']=='rotary' and x['baseline']=='v27b'and x['tag']in ['compact02','coherent01']:rates[int(x['profile'])].append(float(x['delta']))
p=json.load(open('../../tools/cfbench/profiles.json'))
k='edges win gscale rcorr clus anti plant slack'.split()
print('family n',*k,'delta27 sd')
for item in p['profiles']:
 v=rates[item['profile']];print(item['profile'],item['n'],*[round(item['params'].get(t,1 if t in ('gscale','win')else 0),2) for t in k],round(st.fmean(v),3),round(st.stdev(v),3))
