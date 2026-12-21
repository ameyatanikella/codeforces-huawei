import csv
from collections import defaultdict
from pathlib import Path
from statistics import mean,stdev
root=Path('bin/cf_local/runs')
def read(tag):
    records=defaultdict(dict)
    for r in csv.DictReader((root/tag/'scores.csv').open()):
        assert r['status']=='OK' and int(r['valid'])==1
        records[r['input_sha']][r['arm']]=float(r['points'])
    assert len(records)==100
    return records
a,b=read('relay100'),read('weave100')
assert a.keys()==b.keys()
def control(x):
    return (x['v38_original']+x['repeat38'])/2
base=[(control(a[i])+control(b[i]))/2 for i in a]
new=[(a[i]['relay']+b[i]['relay'])/2 for i in a]
diff=[x-y for x,y in zip(new,base)]
print('Matched inputs',len(base))
for k,v in [('v38',base),('relay',new),('paired difference',diff)]:print(k,'%.6f'%(25*mean(v)))
print('SE of paired differences %.6f'%(2.5*stdev(diff)))
print('W/L/T',*[sum(test(x) for x in diff) for test in [lambda x:x>0,lambda x:x<0,lambda x:x==0]])
