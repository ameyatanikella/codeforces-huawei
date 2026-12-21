import sys,csv
from pathlib import Path
from cftrial import read_panel,OUT,sha
tag=sys.argv[1]
results=[]
cols=['calls','feasible','accepted','with_rotations','with_two_or_more','with_three_or_more','span']
for row in read_panel(tag)[1]:
    p=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.err')
    assert sha(p)==row['log_sha']
    for line in p.read_text().splitlines():
        if not line.startswith('SHUTTLE '):continue
        a=list(map(int,line.split()[1:]));assert len(a)==len(cols)
        assert a[:-1]==sorted(a[:-1],reverse=True)
        results.append(dict(arm=row['arm'],file=row['file'],**dict(zip(cols,a))))
with Path('../v37',tag+'_actions.csv').open('w',newline='')as fd:
    w=csv.DictWriter(fd,list(results[0]));w.writeheader();w.writerows(results)
print('arm cases',*cols)
for v in sorted({r['arm'] for r in results}):
    z=[r for r in results if r['arm']==v];print(v,len(z),*[sum(r[k] for r in z)for k in cols])
