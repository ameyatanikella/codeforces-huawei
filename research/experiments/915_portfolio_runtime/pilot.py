import csv,json,os,random,re,statistics,subprocess
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path
p=Path(__file__).parent
d=Path('bin/dunlin_base/balance53')
cases=[x for x in json.load(open(d/'manifest.json'))['cases'] if x['sibling']==1]
assert len(cases)==25
random.Random(915).shuffle(cases)
arms=[('full1',2.4,12345),('full2',2.4,915021),('half1',1.2,12345),('half2',1.2,915021)]
def run(c):
    f=d/(c['id']+'.in')
    data=f.read_bytes()
    order=arms[:]
    random.Random(c['seed']).shuffle(order)
    row={}
    for a,t,s in order:
        out=p/(c['id']+'_'+a+'.out')
        with out.open('wb') as o:
            subprocess.run(['research/experiments/915_memo/memo'],input=data,stdout=o,env=dict(os.environ,MEMO_CPU='1',MEMO_MODE='1',ROUTE_TL=str(t),ROUTE_RNG=str(s)),check=True,timeout=80)
        report=subprocess.check_output(['bin/scorer',f,out],text=True)
        assert report.startswith('valid: yes')
        row[a]=float(re.search(r'^points: (\S+)',report,re.M)[1])
    return c,row
with (p/'pilot.csv').open('w') as f,ThreadPoolExecutor(3) as pool:
    w=csv.writer(f);w.writerow(['case','n','density','span']+[a for a,_,_ in arms]+['delta'])
    ds=[]
    for fut in as_completed([pool.submit(run,c) for c in cases]):
        c,r=fut.result()
        delta=max(r['half1'],r['half2'])-(r['full1']+r['full2'])/2
        ds.append(delta)
        w.writerow([c['id'],c['n'],c['arcs']/c['n'],c['mean_span']/c['n']]+[r[a] for a,_,_ in arms]+[delta]);f.flush()
        print(c['id'],len(ds),round(delta,4),flush=True)
        if len(ds)%5==0: print('per25',round(25*statistics.mean(ds),4),'SE',round(25*statistics.stdev(ds)/len(ds)**.5,4),flush=True)
