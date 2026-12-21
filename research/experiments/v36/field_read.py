"""Forecast contribution with out-of-family predictions. Input traces stay fixed."""
import csv, math, statistics as st, subprocess, sys, os
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from progress import read, fit
from locate import D

path = Path("cfstat/fieldstudy.csv")
cols = "epoch valid missing rows at hits late start delta first4 next8 mid16 mid32 last80 whole quality bill threat ms".split()

def process(f):
    stem = f.name.split("_thermalpath")[0]
    data = D / stem.split("_")[0] / (stem+".in")
    history = f.with_suffix(".err")
    model = read(history)
    assert model
    with data.open("rb") as stream:
        result = subprocess.run([D/"fieldstudy",history,f],stdin=stream,capture_output=True,text=True,timeout=40)
    if result.returncode:
        raise RuntimeError((f,result.returncode,result.stderr[-450:]))
    lines = result.stdout.strip().splitlines()
    assert len(lines)==4
    rows=[]
    for line in lines:
        rr = dict(zip(cols,map(float,line.split(",")),strict=True))
        out = dict(model,**rr)
        assert abs(rr["quality"]+rr["bill"]+rr["threat"]-rr["whole"])<1.e-6
        if rr["valid"]:
            assert rr["rows"]<=3840 and rr["whole"]>=-1.e-8
            if rr["epoch"]<1:
                assert rr["rows"]<=192 and rr["hits"]<=12
                assert abs(rr["whole"]-rr["first4"]-rr["next8"])<1.e-7
            else:
                assert abs(rr["whole"]-rr["mid16"]-rr["mid32"]-rr["last80"])<1.e-7
        rows.append(out)
    return rows

def collect():
    cases = [f for f in sorted((D/"drift1").glob("*_thermalpath*.bin")) if int(f.name.split("_N")[1].split("_")[0])>=200]
    assert len(cases)==168,len(cases)
    with ThreadPoolExecutor(min(4,int(os.environ.get("WORKERS",4)))) as ex:
        allrows=[r for rr in ex.map(process,cases) for r in rr]
    with path.open("w",newline="") as fh:
        w=csv.DictWriter(fh,list(allrows[0]));w.writeheader();w.writerows(allrows)

def prediction(rows,features,what):
    folds={p:fit(rows,features,p,what)[0] for p in {r["profile"] for r in rows}}
    scores=[folds[r["profile"]](r) for r in rows]
    observed=[r[what] for r in rows]
    log=[math.log(.05+q)for q in observed]
    ranked=sorted(range(len(rows)),key=scores.__getitem__)
    k=len(ranked)//3
    return dict(corr=st.correlation(scores,observed),log_corr=st.correlation(scores,log),
                rmse=math.sqrt(st.fmean((x-y)**2 for x,y in zip(scores,log))),
                low=st.fmean(observed[i]for i in ranked[:k]),high=st.fmean(observed[i]for i in ranked[-k:]))
def main():
    raw=[{k:v if k=="file" else float(v) for k,v in r.items()}for r in csv.DictReader(path.open())]
    terminal={r["file"]:r for r in raw if r["epoch"]==1 and r["valid"]}
    assert len(raw)==672 and len(terminal)==168
    print("epoch valid without previous legal rows ms net first4 next8 total mid16 mid32 last80")
    forecasts=[]
    for t in (1,.70,.55,.80):
        group=[r for r in raw if r["epoch"]==t and r["valid"]]
        print(t,len(group),*[round(st.fmean(r[k]for r in group),5) for k in
                  "missing rows ms delta first4 next8 whole mid16 mid32 last80".split()])
        if t==1:continue
        for r in group:
            r["remaining"]=terminal[r["file"]]["last80"]
            r["terminal"]=terminal[r["file"]]["whole"]
            for c in ("delta","first4","next8","whole"):
                r["x"+c]=math.log(.05+r[c])
        keys=["act","success"]
        pilots=["xdelta","xfirst4","xnext8","hits","missing"]
        for what in ("remaining","beam","terminal"):
            for model,x in [("rates",keys),("probe",pilots),("both",keys+pilots)]:
                fit_stats=prediction(group,x,what)
                forecasts.append(dict(epoch=t,target=what,model=model,**fit_stats))
                if t==.70:print(what,model,*[round(x,5)for x in fit_stats.values()])
    with open("cfstat/field_predictions.csv","w",newline="") as out:
        w=csv.DictWriter(out,list(forecasts[0]));w.writeheader();w.writerows(forecasts)
if __name__=="__main__":
    if "--read" not in sys.argv: collect()
    main()
