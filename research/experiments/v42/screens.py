"""Compact summary of work performed in each development panel."""
import csv, statistics as st, collections as c, re
from pathlib import Path
root=Path(__file__).resolve().parents[2]/'results/v42'
for tag in ('scale','memo','shuttle','sample','runs','cool','live'):
    a=c.defaultdict(dict)
    for r in csv.DictReader((root/(tag+'.csv')).open()):
        a[r['arm']][r['name']]=r
    print(tag,len(a['v36d']),len(a),sum(map(len,a.values())),'runs')
    print('arm / points per 25 / change vs original / change vs v36d / invalid / mean counters when applicable')
    def total(arm):return 25*st.mean(float(x['score']) for x in a[arm].values())
    for i,(label,rows) in enumerate(a.items()):
        assert set(rows)==set(a['v36d'])
        v=total(label)
        use=[x for x in rows.values() if x['chains'] and int(x['chains'])]
        info=[round(st.mean(int(x[k])for x in use),2)for k in ('chains','steps','accepted')] if use else []
        print(label,f'{v:.4f} {v-total("v38_original"):+.4f} {v-total("v36d"):+.4f}',sum(int(x['status'])!=0 for x in rows.values()),*info)
