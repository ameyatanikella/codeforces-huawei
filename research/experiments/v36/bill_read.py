"""Paired predictive validation using old solver orders as the observations."""

from matchfit import D, read_panel, OUT, sha, worker_count, LABELS, COLUMNS
from pathlib import Path
from collections import defaultdict
import os
import sys
import csv
import math
import json
import random
import subprocess
import statistics as st
from concurrent.futures import ThreadPoolExecutor


def jobs():
    tag = "refine"
    plan, rows = read_panel(tag)
    src = OUT / "cases" / "refine"
    profiles = json.loads((src / "manifest.json").read_text())["config"]["profiles"]
    slots = sorted({p["slot"] for p in profiles if p["n"] >= 200})
    random.Random(147730).shuffle(slots)
    learn = sorted(slots[: len(slots) // 2])
    print("training", learn, "others", sorted(set(slots) - set(learn)), flush=True)
    assert learn == [2, 4, 5, 11, 13, 18, 21, 22, 23, 25]
    parts = defaultdict(dict)
    for r in rows:
        if r["arm"] in LABELS:
            parts[r["file"]][r["arm"]] = r
    for k, g in sorted(parts.items()):
        idx = int(g["v20"]["profile"])
        info = profiles[idx - 1]
        assert info["profile"] == idx
        if info["n"] < 200:
            continue
        f = src / (k + ".in")
        assert sha(f) == g["v20"]["input_sha"]
        cmd = [D / "billfit"]
        for a in LABELS:
            path = OUT / "runs" / tag / (k + "_" + a + ".out")
            assert g[a]["valid"] == "1" and sha(path) == g[a]["sha256"]
            cmd.append(path)
        yield k, info["n"], int(info["slot"] not in learn), info["slot"], cmd, f


def scan(job):
    file, n, test, grp, cmd, f = job
    with f.open("rb") as stream:
        r = subprocess.run(cmd, stdin=stream, capture_output=True, text=True, timeout=90)
    if r.returncode:
        raise SystemExit((file, r.returncode, r.stderr[-500:]))
    diag = next(line for line in r.stderr.splitlines() if line.startswith('BILLS '))
    _,positive,count,tm=diag.split()
    values=[]
    for ln in r.stdout.splitlines():
        method,a,rev,changed,m,*v=map(float,ln.split())
        assert len(v)==len(COLUMNS) and (changed or m==n-1) and all(math.isfinite(x) for x in v)
        values.append(dict(file=file,test=test,group=grp,n=n,method=int(method),version=LABELS[int(a)],
                           reverse=int(rev),changed=int(changed),k=int(m),positive=int(positive),eligible=int(count),
                           seconds=float(tm),**dict(zip(COLUMNS,v))))
    assert len({d['method']for d in values})==16
    return values

def scan_all():
    target=Path('cfstat/combined_tax_scores.csv')
    with target.open('w',newline='')as f,ThreadPoolExecutor(worker_count(int(os.getenv('WORKERS','4'))))as pool:
        for j,results in enumerate(pool.map(scan,jobs())):
            if not j:
                w=csv.DictWriter(f,list(results[0]));w.writeheader()
            w.writerows(results)
    print('Inputs',j+1,flush=True)

def report():
    table=defaultdict(lambda:defaultdict(list));timing={}
    for r in csv.DictReader(open('cfstat/combined_tax_scores.csv')):
        g=int(r['group']);key=tuple(int(r[k]) for k in ('test','changed','method'))
        table[key][g].append(tuple(float(r[k])for k in COLUMNS))
        timing[r['file']]=float(r['seconds']),float(r['positive'])/float(r['eligible'])
    by={k:{g:tuple(st.mean(x)for x in zip(*data))for g,data in groups.items()}for k,groups in table.items()}
    avg={k:tuple(st.mean(x)for x in zip(*groups.values()))for k,groups in by.items()}
    print('mean seconds and fraction tightened',*[round(st.mean(s),6)for s in zip(*timing.values())])
    print('step beta train test first top5 top12 top24 reciprocal')
    betas=[0.,.02,.05,.10,.15,.25,.4,-.04]
    for i in range(16):
        print(i,betas[i%8],round(avg[0,0,i][0],6),*[round(x,6)for x in avg[1,0,i][:6]])
    rows=[]
    for ref in [0,8]:
        chosen=min(range(ref+1,ref+7),key=lambda j:avg[0,0,j][0])
        for changed in [0,1]:
            d,e=by[1,changed,chosen],by[1,changed,ref]
            assert d.keys()==e.keys()
            row=dict(method=chosen,reference=ref,beta=betas[chosen%8],changed=changed,groups=len(d))
            for idx in (0,2,4,5):
                delta=[d[k][idx]-e[k][idx]for k in d]
                row[COLUMNS[idx]]=st.fmean(delta)
                row[COLUMNS[idx]+'_se']=st.stdev(delta)/len(delta)**.5
            print('held',*[round(v,6)for v in row.values()])
            rows.append(row)
    with Path('cfstat/combined_tax_test.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)

if __name__=='__main__':
    if '--read' not in sys.argv:scan_all()
    report()
