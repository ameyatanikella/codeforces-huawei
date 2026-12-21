import csv
from collections import defaultdict
s=defaultdict(dict)
for r in csv.DictReader(open('research/experiments/tack/local.csv')):
 s[int(r['rep'])][int(r['case'])]=float(r['score'])
for j in range(4):
 d=[v-s[j][i] for i,v in s[4].items() if i in s[j]]
 print(j,len(d),sum(x>0 for x in d),round(sum(d),5),[round(x,3) for x in d])
