# Compare family runs against the mean of base, base2, base3 (paired by case and seed).
import csv,sys,glob,os,statistics as st
O='research/experiments/v52/fam'
def L(x): return {(r['case'],r['seed']):float(r['points'] or 0) for r in csv.DictReader(open(f'{O}/{x}.csv'))}
bs=[L(b) for b in ('base','base2','base3')]
ref={k:st.mean(b[k] for b in bs) for k in bs[0]}
print('| run | mean/case | SE | p03 | p10 | p23 |\n|---|---|---|---|---|---|')
for f in sorted(glob.glob(f'{O}/*.csv'),key=os.path.getmtime):
    t=os.path.basename(f)[:-4];a=L(t);d={k:a[k]-ref[k] for k in a};per={}
    for (c,s),v in d.items(): per.setdefault(c[:3],[]).append(v)
    v=list(d.values())
    print(f'| {t} | {st.mean(v):+.4f} | {st.pstdev(v)/len(v)**.5:.4f} | '+' | '.join(f'{st.mean(x):+.3f}' for p,x in sorted(per.items()))+' |')
