"""Estimate where the current exploratory run gains points on the paired development panel."""
import statistics as st
import csv,json,collections
from pathlib import Path
from pairedc import read_panel,measure
from cfbench.families import DEFAULTS
table = list(csv.DictReader(open("cfstat/structure01_stages.csv")))
families = json.loads(Path("../cf_local/families_lock.json").read_text())["profiles"]
_,rows=read_panel("structure01")
score = collections.defaultdict(dict)
for r in rows:
    score[r['file']][r['arm']]=float(r['points'])
pool=collections.defaultdict(list)
for r in table:
    pool[int(r['profile'])].append(r)
print("profile N edges window gain exp mean_cost v27b mean_delta sd oracle net beam rate chance")
out=[]
for j,p in enumerate(families,1):
    params=DEFAULTS|p["params"]
    s=[d for k,d in score.items()if k.startswith(f'p{j:02}_')]
    data=pool[j]
    q=lambda u:st.fmean(float(t[u])for t in data)
    arr=[{a:x for a,x in d.items()if not a.startswith("v") or a=="v36c"} for d in s]
    agg=lambda fun:st.fmean(fun(d)for d in arr)
    base=st.fmean(d["v27b"]for d in s)
    mean=agg(lambda d:st.fmean(d.values()))
    r=dict(profile=j,n=p["n"],edges=params["edges"],win=params["win"],gscale=params["gscale"],gexp=params["gexp"],cost=st.fmean(float(t["cost"])/int(t["B"]) for t in rows if int(t["profile"])==j),base=base,vs27=mean-base,sd=agg(lambda d:st.stdev(d.values())),oracle=agg(lambda d:max(d.values()))-mean,net=q("net")/25,beam=q("beam")/25,trials=q("Miters"),hit=q("success"))
    out.append(r)
    print(*[round(x,4) for x in r.values()])
def report(label,b):
    print(label,*[round(sum(t[k]for t in b),4) for k in ('vs27','sd','oracle','net','beam')])
for label,b in [('all',out),('large', [t for t in out if t["n"]>200]),('slow',[t for t in out if t["n"]>200 and t["hit"]<.10]),('free',[t for t in out if t["edges"]<=1]),('weak',[t for t in out if t["gexp"]<2])]:
    report(label,b)
with open('cfstat/opportunity115.csv','w',newline='') as f:
    w=csv.DictWriter(f,list(out[0]));w.writeheader();w.writerows(out)
