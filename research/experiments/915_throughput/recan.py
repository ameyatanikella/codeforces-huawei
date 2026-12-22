import csv,collections,statistics as st,sys,math
d=collections.defaultdict(lambda:collections.defaultdict(list))
for fn in sys.argv[2:]:
    for r in csv.DictReader(open(fn)): d[r['case']][r['arm']].append(float(r['points']))
arms=list(next(iter(d.values())));full=[c for c in d if len(d[c])==len(arms) and min(map(len,d[c].values()))==max(map(len,d[c].values()))]
print('cases',len(full))
for a in arms:
    x=[st.mean(d[c][a])-st.mean(d[c][sys.argv[1]]) for c in full]
    print(f"{a:8s} {st.mean(x)*25:+.3f} se {st.stdev(x)/math.sqrt(len(x))*25:.3f}  wins {sum(v>1e-9 for v in x)} losses {sum(v<-1e-9 for v in x)}")
