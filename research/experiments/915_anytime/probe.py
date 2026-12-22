import os,subprocess,csv,json,random
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

d=Path(__file__).parent
src=Path('bin/cf_local/cases/assignment915_fresh')
cases=[r for r in json.loads((src/'manifest.json').read_text())['cases'] if r['sibling']==2]
random.Random(5629).shuffle(cases)
binary=Path('research/experiments/915_prefix_bridges/memo_cpu')
def run(row):
    out=[]
    f=src/(row['id']+'.in')
    for seconds in (2.15,4.30,8.60):
        p=d/(row['id']+f'_{seconds:.2f}.out')
        with f.open('rb') as stdin,p.open('wb') as stdout:
            subprocess.run([binary],stdin=stdin,stdout=stdout,check=True,timeout=60,
                           env=dict(os.environ,ROUTE_TL=str(seconds),ROUTE_RNG='12345'))
        scores=subprocess.check_output(['bin/scorer',f,p],text=True)
        out.append(float(next(x for x in scores.splitlines() if x.startswith('points:')).split()[1]))
    return [row['id'],row['profile'],*out]
with ThreadPoolExecutor(2) as pool,(d/'scores.csv').open('w') as stream:
    writer=csv.writer(stream)
    writer.writerow(['case','profile','2.15','4.30','8.60'])
    for row in pool.map(run,cases[:12]):
        writer.writerow(row)
        stream.flush()
        print(row,flush=True)
