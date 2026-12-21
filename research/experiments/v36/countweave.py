import sys,csv,collections as co
from pathlib import Path
from cftrial import read_panel,OUT,sha
tag=sys.argv[1]
results=[]
for row in read_panel(tag)[1]:
    p=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.err')
    assert sha(p)==row['log_sha']
    for line in p.read_text().splitlines():
        if not line.startswith('WEAVE '):continue
        calls,cells,changed,edges,large=map(int,line.split()[1:])
        assert changed<=calls and large<=changed
        results.append(dict(arm=row['arm'],file=row['file'],calls=calls,cells=cells,changed=changed,edges=edges,large=large))
with Path('../v37',tag+'_actions.csv').open('w',newline='')as fd:
    w=csv.DictWriter(fd,list(results[0]));w.writeheader();w.writerows(results)
print('arm cases calls states changed edges nonlocal')
for v in sorted({r['arm'] for r in results}):
    z=[r for r in results if r['arm']==v];print(v,len(z),*[sum(r[k] for r in z)for k in ('calls','cells','changed','edges','large')])
