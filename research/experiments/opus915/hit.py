import csv,collections,statistics as st,sys
d=collections.defaultdict(lambda:collections.defaultdict(dict))
for c,a,s,p in csv.reader(open('runs/%s.csv'%sys.argv[1])): d[a][c][s]=float(p)
ks=set.intersection(*[{(c,s) for c in d[a] for s in d[a][c]} for a in d]);best=collections.defaultdict(float)
for a in d:
    for c in d[a]: best[c]=max(best[c],*d[a][c].values())
print(len(ks),'runs each')
for a in d:
    v=[d[a][c][s]-best[c] for c,s in ks];print(a,'mean gap %.4f'%st.mean(v),'hits %d/%d'%(sum(x>-1e-6 for x in v),len(v)),'worst %.3f'%min(v))
