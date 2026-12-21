import csv,sys,statistics as st
def L(t): return {r['case']:float(r['points'] or 0) for r in csv.DictReader(open(f'bin/v92/{t}.csv'))}
ref=L(sys.argv[1])
for t in sys.argv[2:]:
    a=L(t);ks=[k for k in a if k in ref];d=[a[k]-ref[k] for k in ks]
    print(f"| {t} | {st.mean(d)*25:+.3f}/25 | SE {st.pstdev(d)/len(d)**.5*25:.3f} | worst "+", ".join(f"{k[:3]} {a[k]-ref[k]:+.2f}" for k in sorted(ks,key=lambda k:a[k]-ref[k])[:4])+" | best "+", ".join(f"{k[:3]} {a[k]-ref[k]:+.2f}" for k in sorted(ks,key=lambda k:-(a[k]-ref[k]))[:3]))
