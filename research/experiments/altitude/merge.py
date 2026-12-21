import sys,csv,collections,statistics as st
d=collections.defaultdict(dict)
for tag in sys.argv[1:]:
 for x in csv.DictReader(open('bin/altitude/'+tag+'/scores.csv')): d[tag,x['file']][x['arm']]=float(x['points'])
def row(items):
 l=[a['ref']-(a['v38']+a['repeat'])/2 for a in items if all(k in a for k in ['ref','v38','repeat'])]
 if not l:return [0]
 return [len(l),round(st.mean(l),4),round(st.stdev(l)/len(l)**.5,4) if len(l)>1 else 0]
print('all',row(d.values()))
for p in ['p03','p10','p23']:print(p,row([v for (t,f),v in d.items() if f.startswith(p)]))
