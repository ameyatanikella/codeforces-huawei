"""Paired comparison of two independent full-budget Relay builds on the same 100 inputs."""
from pathlib import Path
import csv, math, statistics, sys
from collections import defaultdict
from itertools import combinations
root=Path("bin/cf_local/runs")
tag=sys.argv[1] if len(sys.argv)>1 else "weave100"
rows=defaultdict(dict)
for r in csv.DictReader((root/tag/"scores.csv").open()):
    assert r["status"]=="OK" and int(r["valid"])==1
    assert r['arm'] not in rows[r['file']]
    rows[r["file"]][r["arm"]]=r
ref="v38_original","repeat38"
new="relay","solver_weave_short"
assert all(set(v)==set(ref+new+("v36d",)) for v in rows.values())
pool=defaultdict(list)
for f,r in sorted(rows.items()):
    assert len({x["input_sha"] for x in r.values()})==1
    def score(name):return float(r[name]["points"])
    def links(name):
        p=(root/tag/(f+'_'+name+'.out')).read_text().split()
        return set(zip(p,p[1:]))
    mean=statistics.mean(map(score,ref))
    for k in new:
        pool[k].append(score(k)-mean)
    pool["perfect choice of the 2 new routes"].append(max(map(score,new))-mean)
    pool["perfect choice of the 2 baseline routes"].append(max(map(score,ref))-mean)
    pool["perfect choice of all 5 routes"].append(max(map(score,r))-mean)
    pool["new vs new"].append(score(new[1])-score(new[0]))
    for a,b in [ref,new,(ref[0],new[0]),(ref[0],new[1])]:
        u,v=links(a),links(b)
        pool["changed links "+a+" "+b].append(len(u-v)/max(1,len(u)))
assert len(rows)==100
for key,v in pool.items():
    if key.startswith("changed"):
        print(key,"mean %.1f%% median %.1f%% identical %d"%(100*statistics.mean(v),100*statistics.median(v),sum(x==0 for x in v)))
        continue
    groups=defaultdict(list)
    for k,x in zip(sorted(rows),v):groups[k[:3]].append(x)
    assert len(groups)==25 and all(len(x)==4 for x in groups.values())
    byprofile=[statistics.mean(x) for x in groups.values()]
    print(key,"delta25 %+.4f SE cases %.4f SE grouped by profile %.4f"%(sum(byprofile),2.5*statistics.stdev(v),5*statistics.stdev(byprofile)))
