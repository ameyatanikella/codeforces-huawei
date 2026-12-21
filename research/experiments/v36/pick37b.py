"""Prespecified, per-input choice for the three complete compact experiments."""
from pathlib import Path
import csv,json,sys
from cftrial import OUT, RESEARCH, read_panel,sha
from cfbench.effects import measure
from verified37 import sources
CAND=('equator37','stride37','together37')
TAG=('maps37first','maps37shh')
def study(tags=TAG):
 data=[(t,*read_panel(t))for t in tags]
 root=RESEARCH/'results/v37'
 rows=[]
 for name in CAND:
    info,readable,packed=sources(name)
    for t,p,v in data:
        ids={a['name']:a['source_sha'] for a in p['arms']}
        assert ids[name]==info['sha256'] and ids['v36d']==info['parent_sha256']
        assert p['baseline']=='v36d'
        sel=[q for q in v if q['arm']==name]
        assert len(sel)==len(p['sources']) and len(sel)==(25 if t==TAG[1] else 50)
        for ref in ['v36d','v27b','v36c','v20']:
            z,_=measure([(t,p,v)],name,ref)
            h=dict(arm=name,ref=ref,tag=t,n=z['n'],**z['per25'],lo=z['profile_bootstrap95'][0],hi=z['profile_bootstrap95'][1],
                   wlt='/'.join(map(str,z['WLT'])),fails=z['status_failures'],failed_controls=z['control_failures'],
                   wall=max(float(q['time']) for q in sel),rss=max(float(q['rss']) for q in sel),crlf=info['crlf'])
            rows.append(h)
            if ref=='v36d':print(t,name,ref,*[round(h[a],5)for a in ['delta','lo','hi','gain','cost','risk']],h['wlt'],h['fails'])
    if len(tags)>1:
        tr=[r for r in rows if r['arm']==name and r['ref']=='v36d']
        assert len(tr)==2
 by={}
 for name in CAND:
    m=[q for q in rows if q['ref']=='v36d'and q['arm']==name]
    by[name]=sum(q['n']*q['delta'] for q in m)/sum(q['n'] for q in m)
 if len(tags)>1:
    with (root/'shortlist.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    picked=sorted([a for a in CAND if not any(r['fails'] for r in rows if r['arm']==a)],key=lambda a:-by[a])
    print('Order among valid compact builds',[(a,round(by[a],6))for a in picked])
    (root/'shortlist.json').write_text(json.dumps(dict(method='input-weighted delta vs v36d',ranking=picked,effects=by),indent=2)+'\n')
 return rows
if __name__=='__main__':study(tuple(sys.argv[1:]) or TAG)
