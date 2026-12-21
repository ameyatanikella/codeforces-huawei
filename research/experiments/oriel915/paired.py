import sys,csv,collections,statistics as st,math
from bench import D
d=collections.defaultdict(dict)
for tag in sys.argv[1].split(','):
 for r in csv.DictReader((D/(tag+'.csv')).open()):
  d[r['arm']][r['case']]=float(r['score'])
rr=sys.argv[2].split(',')
cs=set.intersection(*(set(d[k]) for k in rr))
ref={k:st.mean(d[a][k] for a in rr)for k in cs}
g=sorted({k.split('/')[0] for k in cs})
print('%-23s %4s %6s %5s %5s %7s'%('arm','n','mean25','se','med','W-L'),*g)
for a in sys.argv[3:] or sorted(d):
 v={k:x-ref[k]for k,x in d[a].items()if k in ref}
 if len(v)<2:continue
 group=[25*st.mean([x for k,x in v.items()if k.partition('/')[0]==s]or[0])for s in g]
 print('%-23s %4d %+6.3f %.3f %+.2f %3d/%3d'%(a,len(v),25*st.mean(v.values()),25*st.stdev(v.values())/math.sqrt(len(v)),25*st.median(v.values()),sum(x>1e-7 for x in v.values()),sum(x<-1e-7 for x in v.values())),*['%+.2f'%x for x in group])
