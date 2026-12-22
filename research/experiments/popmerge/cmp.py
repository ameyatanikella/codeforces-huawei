import csv,collections,statistics as s,sys
d=collections.defaultdict(lambda:collections.defaultdict(list))
for f in sys.argv[2:]:
    for r in csv.DictReader(open(f)):d[r['case']+f][r['arm']].append(float(r['points']))
b=sys.argv[1];A=sorted({a for v in d.values() for a in v}-{b});n=len(d)
for a in A:
    x=[s.mean(v[a])-s.mean(v[b]) for v in d.values() if a in v and b in v]
    print(f'{a:>8} - {b}: {25*s.mean(x):+.3f} +/- {25*s.stdev(x)/len(x)**.5:.3f} per 25, win {sum(y>1e-9 for y in x)} loss {sum(y<-1e-9 for y in x)} n {len(x)}')
