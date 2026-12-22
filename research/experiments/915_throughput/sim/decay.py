# how much each kind of plain case still gains from time, from finished runs only
import csv,collections,re,sys
d=collections.defaultdict(list)
for c,v,s,y in csv.reader(open('plain1.csv')):
    if v=='memo915crowd':d[re.split('_s\\d',c.split('/')[-1])[0]].append(float(y))
print({k:[round(x,3) for x in v] for k,v in d.items()})
