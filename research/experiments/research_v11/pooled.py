# usage: pooled.py CSV ctrl1,ctrl2,... -> each arm vs the per-instance mean of all control bins (all seeds)
import csv,sys,collections,statistics as st
rows=list(csv.DictReader(open(sys.argv[1])));ctrl=sys.argv[2].split(',')
d=collections.defaultdict(lambda: collections.defaultdict(list))
for r in rows: d[(r['set'] if 'set' in r else r[list(r)[0]],r['file'])][r['solver']].append(float(r['points']))
bins=sorted({b for v in d.values() for b in v})
for grp in sorted({k[0] for k in d})+['ALL']:
    keys=[k for k in d if grp=='ALL' or k[0]==grp]
    base={k:st.mean([x for c in ctrl for x in d[k][c]]) for k in keys};tot=sum(base.values())
    for b in bins:
        g=[st.mean(d[k][b])-base[k] for k in keys]
        print('%-5s %-24s %+.3f%%  %2dW %2dL  t=%+.2f'%(grp,b,100*sum(g)/tot,sum(x>0 for x in g),sum(x<0 for x in g),st.mean(g)*len(g)**.5/st.stdev(g)))
