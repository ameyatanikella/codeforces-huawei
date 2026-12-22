import subprocess,os,re,statistics,csv,sys
from pathlib import Path

p=Path(__file__).parent
group=sys.argv[1]
if group=='balance64':
    routes=Path('research/experiments/915_memo').glob('balance64_1_*_65short.out')
    prefix,suffix='balance64_1_','_65short.out'
else:
    routes=Path('research/experiments/915_memo_basin').glob('balance59_*_base.out')
    prefix,suffix='balance59_','_base.out'
cases=sorted(routes)

def score(inp,o):
    report=subprocess.check_output(['bin/scorer',inp,o],text=True)
    return float(re.search(r'points: (\S+)',report)[1])

with (p/(group+'.csv')).open('w') as stream:
    writer=csv.writer(stream)
    writer.writerow(['case','memo','allcuts','delta'])
    deltas=[]
    for src in cases:
        case=src.name.removeprefix(prefix).removesuffix(suffix)
        inp=Path('bin/dunlin_base')/group/(case+'.in')
        out=p/(group+'_'+case+'.out')
        env=dict(os.environ,ROUTE_TL='.16',CUT_REPLAY=str(src))
        if int(case.split('_N')[1])<200:env['CUT_AUDIT']='1'
        with inp.open('rb') as f,out.open('wb') as g:
            subprocess.run([p/'replay'],stdin=f,stdout=g,env=env,check=True)
        before,after=score(inp,src),score(inp,out)
        delta=after-before
        writer.writerow([case,before,after,delta])
        deltas.append(delta)
        print(case,round(delta,6),flush=True)
    print('total',sum(deltas),'SE',statistics.stdev(deltas)*len(deltas)**.5)
