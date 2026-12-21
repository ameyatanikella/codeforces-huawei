"""Work and diversity at complete resampling checkpoints."""
from pathlib import Path
import sys,csv,collections,statistics as st
for t in sys.argv[1:]:
    rows=list(csv.DictReader(open('research/results/v39/'+t+'.csv')))
    arms=list(dict.fromkeys(r['arm'] for r in rows))
    print(t)
    d=collections.defaultdict(list)
    for r in rows:
        k=arms.index(r['arm'])
        p=Path('bin/v39_study')/t/(r['name']+'.'+str(k)+'.log')
        if not p.exists():continue
        for line in p.read_text().splitlines():
            if not line.startswith('pop '):continue
            n,m,e,z=map(float,line.split()[1:])
            if n:d[k].append((n,m/n,e/n,z/n))
    print('arm | cases | generations | surviving unique | effective parents | differing links')
    for k,v in d.items():print(k,len(v),*(f'{st.mean(w):.3f}' for w in zip(*v)))
