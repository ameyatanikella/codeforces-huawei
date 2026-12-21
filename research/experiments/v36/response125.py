"""Read an instrumented measurement using equal family weights and matched controls."""
import csv, math,statistics as st, sys,collections as co
from pathlib import Path
from pairedc import measure,read_panel

def stats(values):
    groups=co.defaultdict(list)
    for k,v in values: groups[k].append(v)
    v=[st.fmean(f) for f in groups.values()]
    assert len(v)>=3
    return st.fmean(v),st.stdev(v)/math.sqrt(len(v))

def study(tag,base=None):
    body=co.defaultdict(dict)
    panel=[(tag,*read_panel(tag))]
    for r in csv.DictReader(open('cfstat/'+tag+'_stages.csv')):
        body[r["arm"]][r["file"]]={k:float(z)for k,z in r.items() if k not in ("arm","file","status")}
    if base is None:base='studyc'if 'studyc'in body else 'counter'
    rows=[]
    def change(arm,ref,k,ratio=False):
        values=[]
        for key,r in body[arm].items():
            b=body[ref][key]
            if ratio and (b[k]<=0 or r[k]<=0):continue
            values.append((b['profile'],math.log(r[k]/b[k]) if ratio else r[k]-b[k]))
        m,se=stats(values)
        return (math.exp(m)if ratio else m),se
    for a in sorted(body):
        if a==base:continue
        est=measure(panel,a,base)[0]
        row=dict(tag=tag,arm=a,baseline=base,**{k:est['per25'][k] for k in ('delta','gain','cost','risk','failure')})
        for k in ("pre","net","beam","Miters","Mrate","chains","hit","success"):
            row[k],row[k+"_se"]=change(a,base,k,k not in ("pre","net","beam"))
        assert abs(row["delta"]-sum(row[k]for k in ("pre","net","beam")))<1.e-6
        if any(s['name']=='v36d' for s in panel[0][1]['arms']):row['vs36d']=measure(panel,a,'v36d')[0]['per25']['delta']
        row['vs27b']=measure(panel,a,"v27b")[0]['per25']['delta']
        row['work_ok']=int(row['chains']>=.95)
        rows.append(row)
    with Path('cfstat',tag+'_work.csv').open('w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    primary='vs36d' if 'vs36d'in rows[0] else 'vs27b'
    fields=[primary]+"delta gain cost risk pre net beam Miters chains hit success".split()
    print(tag, base,*fields)
    for row in sorted(rows,key=lambda v:-v[primary]):
        print(row["arm"],*[round(row[k],4)for k in fields])
if __name__=='__main__':
    for tag in sys.argv[1:]:study(*tag.split(':'))
