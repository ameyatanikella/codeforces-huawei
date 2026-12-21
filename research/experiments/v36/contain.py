import csv,collections as co,statistics as st
d=co.defaultdict(list)
for r in csv.DictReader(open('contain1.csv')):d[int(r['a']),int(r['b'])].append(r)
cols='degree one three self other pos pos2 rare rare2 rank5 r5 r12 c5 stable error disagree'.split()
print('a b',*cols)
for k,t in sorted(d.items()):
 print(*k,*[round(st.mean(float(v[c])for v in t),4)for c in cols])
