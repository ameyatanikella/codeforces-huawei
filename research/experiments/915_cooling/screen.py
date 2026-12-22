import csv, json, os, random, re, statistics, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
folder=Path(__file__).parent
group=sys.argv[1] if len(sys.argv)>1 else 'balance68'
sib=int(sys.argv[2]) if len(sys.argv)>2 else 1
budget=float(sys.argv[3]) if len(sys.argv)>3 else 2.4
d=Path('bin/dunlin_base')/group
cases=[x for x in json.load(open(d/'manifest.json'))['cases'] if x['sibling']==sib]
assert len(cases)==25
random.Random(91547).shuffle(cases)
arms=[('47base','47',0),('65base','65',0),('47slow','47',1),('65slow','65',1),('47price','47',3),('65price','65',3)]
def run(case):
    order=arms[:]
    random.Random(case['seed']).shuffle(order)
    input_file=d/(case['id']+'.in')
    data=input_file.read_bytes()
    results=[]
    for label,version,mode in order:
        env=dict(os.environ,COOL_CPU='1',COOL_MODE=str(mode),ROUTE_TL=str(budget),ROUTE_RNG='12345')
        out=folder/f"{group}_{sib}_{case['id']}_{label}.out"
        start=time.monotonic()
        with out.open('wb') as f:
            subprocess.run([folder/('p'+version)],input=data,stdout=f,env=env,check=True,timeout=90)
        elapsed=time.monotonic()-start
        report=subprocess.check_output(['bin/scorer',str(input_file),str(out)],text=True)
        assert report.startswith('valid: yes'),report
        pts=float(re.search(r'^points: (\S+)',report,re.M)[1])
        results.append((case['id'],case['family'],label,pts,elapsed))
    return results
output=folder/(group+'_'+str(sib)+'.csv')
all_rows=[]
with output.open('w') as f, ThreadPoolExecutor(3) as pool:
    writer=csv.writer(f);writer.writerow(['case','family','arm','points','wall'])
    for future in as_completed([pool.submit(run,c) for c in cases]):
        rows=future.result()
        all_rows.extend(rows);writer.writerows(rows);f.flush()
        pts={r[2]:r[3] for r in rows}
        print(rows[0][0],len(all_rows)//len(arms),*[round(pts[a]-pts[a[:2]+'base'],4) for a in ('47slow','65slow','47price','65price')],flush=True)
        by={}
        for i,fam,a,p,t in all_rows:by.setdefault(i,{})[a]=p
        if len(by)%5==0:
            for a in ['47slow','65slow','47price','65price']:
                diffs=[r[a]-r[a[:2]+'base'] for r in by.values()]
                se=25*statistics.stdev(diffs)/len(diffs)**.5
                print(a,'equiv',round(25*statistics.mean(diffs),4),'SE',round(se,4),flush=True)
