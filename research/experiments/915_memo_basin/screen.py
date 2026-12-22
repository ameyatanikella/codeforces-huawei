import csv, json, os, random, re, statistics, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
folder=Path(__file__).parent
group=sys.argv[1] if len(sys.argv)>1 else 'balance59'
sib=int(sys.argv[2]) if len(sys.argv)>2 else 1
budget=float(sys.argv[3]) if len(sys.argv)>3 else 2.4
d=Path('bin/dunlin_base')/group
cases=[x for x in json.load(open(d/'manifest.json'))['cases'] if x['sibling']==sib]
assert len(cases)==25
rng=random.Random(3915)
rng.shuffle(cases)
arms=[('base',0),('base2',0),('stable',1),('escape',2),('bigescape',3),('archive',4),('pricearchive',5)]
def run(case):
    order=arms[:]
    random.Random(case['seed']).shuffle(order)
    input_file=d/(case['id']+'.in')
    data=input_file.read_bytes()
    results=[]
    for label,mode in order:
        env=dict(os.environ,CIRCUIT_CPU='1',CIRCUIT_MODE=str(mode),ROUTE_TL=str(budget),ROUTE_RNG='12345')
        out=folder/f"{group}_{case['id']}_{label}.out"
        start=time.monotonic()
        with out.open('wb') as f:
            subprocess.run([folder/'basin'],input=data,stdout=f,env=env,check=True,timeout=90)
        elapsed=time.monotonic()-start
        report=subprocess.check_output(['bin/scorer',str(input_file),str(out)],text=True)
        assert report.startswith('valid: yes'),report
        pts=float(re.search(r'^points: (\S+)',report,re.M)[1])
        results.append((case['id'],case['family'],label,pts,elapsed))
    return results
output=folder/(group+'.csv')
all_rows=[]
with output.open('w') as f, ThreadPoolExecutor(3) as pool:
    writer=csv.writer(f);writer.writerow(['case','family','arm','points','wall'])
    for future in as_completed([pool.submit(run,c) for c in cases]):
        rows=future.result()
        all_rows.extend(rows);writer.writerows(rows);f.flush()
        pts={r[2]:r[3] for r in rows}
        base=(pts['base']+pts['base2'])/2
        print(rows[0][0],len(all_rows)//len(arms),*[round(pts[a]-base,4) for a in ('stable','escape','bigescape','archive','pricearchive')],flush=True)
        by={}
        for i,fam,a,p,t in all_rows:by.setdefault(i,{})[a]=p
        if len(by)%5==0:
            for a in ['base','stable','escape','bigescape','archive','pricearchive']:
                diffs=[r[a]-(r['base']+r['base2'])/2 for r in by.values()]
                se=25*statistics.stdev(diffs)/len(diffs)**.5
                print(a,'equiv',round(25*statistics.mean(diffs),4),'SE',round(se,4),flush=True)
