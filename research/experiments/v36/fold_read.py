from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import os
import sys
import subprocess
import csv
import statistics as st
from locate import D


def observe(pair):
    f, seed = pair
    stem = f.name.split("_thermalpath")[0]
    folder = stem.split("_")[0]
    other = f.with_name(f.stem + ":ROUTE_RNG=93871.bin")
    if seed:
        f, other = other, f
    files = [f.with_suffix(".err"), f, f.with_suffix(".out"), other.with_suffix(".out")]
    with (D / folder / (stem + ".in")).open("rb") as stream:
        p = subprocess.run(
            [D / "fold_study", *files], stdin=stream, capture_output=True, text=True, timeout=20
        )
    if p.returncode:
        raise ValueError((f, p.returncode, p.stderr[-250:]))
    if p.stderr:
        (D/'fold_examples'/f'{stem}_{seed}.txt').write_text(p.stderr)
    lines = p.stdout.strip().splitlines()
    assert len(lines) == 12
    return [stem + "," + str(seed) + "," + line for line in lines]


def collect():
    (D/"fold_examples").mkdir(exist_ok=True)
    inputs = [
        (f, s)
        for f in sorted((D / "drift1").glob("*_thermalpath.bin"))
        if int(f.name.split("_N")[1].split("_")[0]) >= 200
        for s in (0, 1)
    ]
    with ThreadPoolExecutor(min(int(os.environ.get("WORKERS", 4)), 4)) as ex:
        with open("cfstat/folding_by_epoch.csv", "w") as out:
            print(
                "name,seed,epoch,n,mode,old,q,calls,possible,useful,many,three,strict,taken,real,single,whole,profit,gain,cost,risk,relief,maxone,maxfull,same,other,over1e9,abserror",
                file=out,
            )
            for lines in ex.map(observe, inputs):
                for line in lines:
                    print(line, file=out)


def read():
    groups=defaultdict(list)
    for r in csv.DictReader(open('cfstat/folding_by_epoch.csv')):
        groups[r['epoch'],r['mode']].append({k:float(v)for k,v in r.items()if k!='name'})
    assert len(groups)==12
    print("Log approximation over 1e-9, max",int(sum(r["over1e9"] for g in groups.values() for r in g)),max(r["abserror"] for g in groups.values()for r in g))
    print('epoch mode cases tests single_OK% all_OK% among_positives_multi% triple% strict% max_one max_all single all actual gain cost risk relief same other')
    for key,rr in groups.items():
        def total(k):
            return sum(t[k]for t in rr)
        n=total('q');p=max(1,total('useful'))
        print(*key,len(rr),int(n),*[round(x,6) for x in (
          100*total('possible')/n,100*total('useful')/n,100*total('many')/p,100*total('three')/p,100*total('strict')/p,
          total('maxone')/len(rr),total('maxfull')/len(rr),*(total(k)/n for k in 'single whole profit gain cost risk relief same other'.split()))])

if __name__=='__main__':
    if '--read' not in sys.argv:collect()
    read()
