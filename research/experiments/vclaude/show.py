# Paired comparison vs BASE arm, scaled to 25 tests; bootstrap over cases.
import csv,sys,random,statistics as st,collections
base=sys.argv[2] if len(sys.argv)>2 else 'compass'
x=collections.defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1])):x[r['arm']][r['case'],r['seed']]=float(r['points'])
B=x[base];cs=sorted({c for c,_ in B});R=random.Random(1)
print(f'| arm | n | total25 | Δ vs {base} | 90% CI | wins/losses |\n|---|---:|---:|---:|---|---|')
for k,a in sorted(x.items(),key=lambda kv:-sum(kv[1].values())):
 keys=[q for q in B if q in a];per=collections.defaultdict(list)
 for q in keys:per[q[0]].append(a[q]-B[q])
 d={c:st.mean(v) for c,v in per.items()};n=len(d)
 tot=25*st.mean([a[q] for q in keys])
 m=25*st.mean(d.values());bs=sorted(25*st.mean(R.choices(list(d.values()),k=n)) for _ in range(2000))
 w=sum(v>1e-9 for v in d.values());l=sum(v<-1e-9 for v in d.values())
 print(f'| {k} | {len(keys)} | {tot:.3f} | {m:+.3f} | [{bs[100]:+.3f}, {bs[1899]:+.3f}] | {w}/{l} |')
