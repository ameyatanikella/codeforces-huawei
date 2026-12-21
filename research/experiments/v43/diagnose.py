"""Summarize score differences as measured, without any new solver selection."""
from pathlib import Path
import csv,statistics as st,collections,sys
r=Path('research/results/v43')
for tag in sys.argv[1:]:
    t=collections.defaultdict(dict)
    for x in csv.DictReader((r/(tag+'.csv')).open()):
        assert int(x['status'])==0
        t[x['name']][x['arm']]=float(x['score'])
    def mean0(row):return st.mean(p for a,p in row.items() if a.startswith('v38_original'))
    d=[q['release']-mean0(q) for q in t.values()]
    print(tag,len(d),'signed mean per 25',round(st.mean(d)*25,5),'average win and loss',*(round(st.mean(g),6)if g else 0 for g in [[x for x in d if x>1e-9],[x for x in d if x< -1e-9]]))
    def delta(f):return round(25*st.mean(f(q)-mean0(q) for q in t.values()),5)
    print('   Hypothetical per-order best among both original runs',delta(lambda q:max(v for a,v in q.items()if a.startswith('v38_original'))),'adding v43',delta(lambda q:max(v for a,v in q.items()if a!='v36d')),'adding v36d',delta(lambda q:max(q.values())))
    print('   Mean change with largest outlying gain and loss removed separately (same denominator)',round(25*(sum(d)-max(d))/len(d),5),round(25*(sum(d)-min(d))/len(d),5))
