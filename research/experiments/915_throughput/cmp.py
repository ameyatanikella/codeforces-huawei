import csv,sys,collections,statistics as st,math
d=collections.defaultdict(dict);it=collections.defaultdict(dict)
for fn in sys.argv[2:]:
    for r in csv.DictReader(open(fn)): d[r['case']][r['arm']]=float(r['points']);it[r['case']][r['arm']]=int(r['iters'])
base=sys.argv[1].split(',')
arms=[a for a in next(iter(d.values()))]
print('cases',len(d),'invalid',sum(v<0 for c in d.values() for v in c.values()))
print('arm | mean/25 | diff/25 | SE | W-L-T | iter ratio')
for a in arms:
    x=[];ir=[]
    for c in d:
        if a not in d[c] or any(b not in d[c] for b in base):continue
        b=st.mean(d[c][q] for q in base);x.append(d[c][a]-b)
        bi=st.mean(it[c][q] for q in base)
        if bi:ir.append(it[c][a]/bi)
    n=len(x)
    m=st.mean(d[c][a] for c in d if a in d[c])
    # cluster by profile
    g=collections.defaultdict(list)
    for c,v in zip([c for c in d if a in d[c]],x): g[c[:3]].append(v)
    pm=[st.mean(v) for v in g.values()]
    se=st.stdev(pm)/math.sqrt(len(pm))*25 if len(pm)>1 else 0
    print(f"{a} | {m*25:.3f} | {st.mean(x)*25:+.3f} | {se:.3f} | {sum(v>1e-9 for v in x)}-{sum(v<-1e-9 for v in x)}-{sum(abs(v)<=1e-9 for v in x)} | {st.median(ir) if ir else 0:.3f}")
