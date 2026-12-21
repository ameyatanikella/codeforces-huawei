"""Usage and attributable score changes on the pivot development panel."""
from factorc import analyze, read_panel, st, csv
from cfbench import OUT, sha
from collections import defaultdict
tag="pivots01"
p,records=read_panel(tag)
metrics=defaultdict(list)
rows=[]
labels="calls joins checked admissible both single positive best charge".split()
for r in records:
    if not r["arm"].startswith("p") or r["status"]!="OK":continue
    f=OUT/"runs"/tag/(r["file"]+"_"+r["arm"]+".err")
    assert sha(f)==r["log_sha"]
    q={x.split()[0]:x.split()[1:]for x in f.read_text().splitlines()if x.strip()}
    if "PIVOT"not in q:continue
    v=list(map(int,q["PIVOT"]))
    assert len(v)==len(labels) and v[0]>=v[4]+v[5]>=max(v[6:]) and v[2]>=v[3]>=v[4]+v[5]
    if r["arm"]=="p2":assert not v[5]
    if r["arm"]=="p3":assert not v[4]
    metrics[r["arm"]].append(v)
    rows.append(dict(file=r["file"],arm=r["arm"],**dict(zip(labels,v))))
with open("cfstat/"+tag+"_usage.csv","w",newline="")as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
print("arm n",*labels)
for name,x in sorted(metrics.items()):print(name,len(x),*[round(st.fmean(v),1)for v in zip(*x)])
ct={"full":[("p1","p0")],"combined":[("p2","p0")],"separate":[("p3","p0")],"both_vs_single":[("p1","p3")],
    "dual_only_vs_single":[("p2","p3")],"idle":[("p0","counter")]}
for i,name in enumerate("small large late uniform deterministic weakness frequent".split(),4):ct[name]=[("p"+str(i),"p1")]
analyze(tag,ct)
