import sys,csv,statistics as st
from pathlib import Path
from cftrial import read_panel,OUT,sha
tag=sys.argv[1]
out=[]
for row in read_panel(tag)[1]:
    p=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.err')
    assert sha(p)==row['log_sha']
    for line in p.read_text().splitlines():
        if line.startswith('MIRROR '):
            k,t,r=map(float,line.split()[1:]);assert k%2==0
            loops=next(l.split()for l in p.read_text().splitlines()if l.startswith('LOOP '))
            out.append(dict(arm=row['arm'],file=row['file'],turns=k,overhead=t/float(loops[-1]),reverse=r/float(loops[1])))
with Path('../v37',tag+'_actions.csv').open('w',newline='')as fd:
    w=csv.DictWriter(fd,list(out[0]));w.writeheader();w.writerows(out)
print('arm cases changes overhead reverse')
for v in sorted({r['arm'] for r in out}):
    z=[r for r in out if r['arm']==v];print(v,len(z),*[round(st.mean(r[k] for r in z),5)for k in ('turns','overhead','reverse')])
