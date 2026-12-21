"""Meeting move opportunities and outcomes without using them as independent scores."""
import csv,statistics as st,sys
from pathlib import Path
from cftrial import OUT,read_panel,sha
def collect(tag):
    plan,rows=read_panel(tag)
    records=[]
    for row in rows:
        p=OUT/'runs'/tag/(row['file']+'_'+row['arm']+'.err')
        assert sha(p)==row['log_sha']
        for line in p.read_text().splitlines():
            if line.startswith('MEET37 '):
                calls,tries,slots,changed,both,far=map(int,line.split()[1:])
                assert far<=changed and both<=changed<=tries<=calls
                records.append(dict(arm=row['arm'],file=row['file'],profile=row['profile'],calls=calls,tries=tries,slots=slots,changed=changed,both=both,far=far))
    assert records
    with Path('../v37',tag+'_activity.csv').open('w',newline='')as fh:
        w=csv.DictWriter(fh,list(records[0]));w.writeheader();w.writerows(records)
    print('arm inputs attempts positions accepted two moved over12')
    for name in sorted({r['arm'] for r in records}):
        batch=[r for r in records if r['arm']==name]
        print(name,len(batch),*[sum(r[k] for r in batch) for k in ('tries','slots','changed','both','far')])
if __name__=='__main__':
    for tag in sys.argv[1:]:collect(tag)
