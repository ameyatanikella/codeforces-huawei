import csv,statistics as st
from collections import defaultdict
a=defaultdict(dict)
for row in list(csv.reader(open('research/results/official_results.csv')))[1:]:
 try:a[row[0]][int(row[1])]=float(row[4])
 except ValueError:pass
a={k:r for k,r in a.items() if set(r)==set(range(1,26)) and min(r.values())>0}
best={i:max(r[i] for r in a.values()) for i in range(1,26)}
print(len(a),sum(best.values()))
for k in ['pathlk65_g23','pathlk65_memo1024_g23']+[k for k in a if k.startswith('memo915')]:
 r=a[k];print(k,round(sum(r.values()),4),sum(r[i]==best[i] for i in best),sorted(((round(best[i]-r[i],4),i) for i in best),reverse=True)[:6])
