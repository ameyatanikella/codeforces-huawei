from pathlib import Path
import statistics as st,csv
root=Path('research/experiments/v52/fam')
def read(name):
 d={(r['case'],r['seed']):float(r['points']) for r in csv.DictReader((root/(name+'.csv')).open())}
 assert len(d)==36 and min(d.values())>0
 return d
a,b=read('ref76'),read('ref76b')
print('| Probe | Per case vs paired v38 | SE | p03 | p10 | p23 |')
print('|---|---:|---:|---:|---:|---:|')
for arm in 'ctrl76 fork76 deep76 graph77 zone77 focus77 fee78 far78 near78 recent79 tabu79 short79'.split():
 d=read(arm)
 diff={k:d[k]-(a[k]+b[k])*.5 for k in a}
 print('|',arm,'|',' | '.join('%+.4f'%v for v in [st.mean(diff.values()),st.stdev(diff.values())/6]+[st.mean(v for k,v in diff.items() if k[0].startswith(p)) for p in ('p03','p10','p23')]),'|')
