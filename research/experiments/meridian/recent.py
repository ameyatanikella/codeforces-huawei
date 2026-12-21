import csv,collections,statistics as st
z=collections.defaultdict(list)
for a,i,t,m,p in list(csv.reader(open('research/results/official_results.csv')))[1:]:z[a].append(float(p))
z={a:w for a,w in z.items() if len(w)==25}
a=sorted(z,key=lambda a:-sum(z[a]))
print('complete',len(a),'envelope',sum(map(max,zip(*z.values()))))
best=z['kagu_g23']
print('kagu vs best of each top 40; vs mean last 65, per-test SD')
g=[z[i] for i in list(z)[-65:] if sum(z[i])>913]
sd=0
for i in range(25):
    w=[c[i]for c in g]
    gap=max(z[x][i]for x in a[:40])-best[i]
    sd+=st.variance(w)
    print(i+1,*(f'{j:.4f}' for j in (gap,best[i]-st.mean(w),st.stdev(w),max(w)-st.mean(w))))
print(len(g),st.mean(map(sum,g)),st.stdev(map(sum,g)),sd**.5)
