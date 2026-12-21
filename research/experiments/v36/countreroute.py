import sys,csv
from pathlib import Path
from cftrial import read_panel,OUT,sha
tag=sys.argv[1]
results=[]
cols="calls steps checked connected open legal k3 k5 k7 k9 k11 k13 k15 k17 k19 k21 k23 k25 k27 k29 k31 k33 k35 k37 k39".split()
for row in read_panel(tag)[1]:
    p=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.err')
    assert sha(p)==row['log_sha']
    for line in p.read_text().splitlines():
        if not line.startswith('CIRCUIT '):continue
        a=list(map(int,line.split()[1:]));assert len(a)==len(cols)
        assert a[1]>=a[2]>=a[3]>=a[4]>=a[5] and a[0]>=sum(a[6:])
        results.append(dict(arm=row['arm'],file=row['file'],**dict(zip(cols,a))))
with Path('../v37',tag+'_actions.csv').open('w',newline='')as fd:
    w=csv.DictWriter(fd,list(results[0]));w.writeheader();w.writerows(results)
print('arm cases',*cols)
for v in sorted({r['arm'] for r in results}):
    z=[r for r in results if r['arm']==v];print(v,len(z),*[sum(r[k] for r in z)for k in cols])
