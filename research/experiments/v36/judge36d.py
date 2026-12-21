"""Pair all named recent submissions to v36d within compiler on the official set."""
import csv,collections,re
from decimal import Decimal as D
from statistics36 import RESEARCH,keys
from pairedc import intervals,signflips
from cfbench.effects import interval

def paired():
    data=collections.defaultdict(lambda:collections.defaultdict(dict))
    for row in csv.DictReader((RESEARCH/'results/official_results.csv').open()):
        name,sep,std=row['version'].rpartition('_g')
        if not sep or not re.fullmatch(r'v(?:3[6-9]|[4-9]\d)[a-z]?',name):continue
        k=int(row['test'])
        assert k not in data[name][std]
        data[name][std][k]=D(row['points'])
    base=data['v36d']
    assert set(base)=={'20','23'} and all(set(z)==set(keys) for z in base.values())
    lines=[];cases=[];samples=[]
    for name in sorted(data,key=lambda s:(s!='v36d',s)):
        now=data[name]
        if set(now)!=set(base) or any(set(z)!=set(keys)for z in now.values()):continue
        delta={std:[now[std][k]-base[std][k] for k in keys]for std in base}
        avg=[(x+y)/2 for x,y in zip(delta['20'],delta['23'])]
        vector=list(map(float,avg))
        lo,hi=interval(vector)
        wlt='/'.join(str(sum((x>0)-(x<0)==s for x in avg))for s in (1,-1,0))
        z=dict(arm=name,primary='v36d',total20=sum(now['20'].values()),delta20=sum(delta['20']),total23=sum(now['23'].values()),delta23=sum(delta['23']),
               average=sum(sum(x.values())for x in now.values())/2,delta=sum(avg),low=lo,high=hi,wlt=wlt,**intervals(vector))
        if name!='v36d':samples.append(vector)
        lines.append(z)
        for i,k in enumerate(keys):
            cases.append(dict(arm=name,case=k,vs='v36d',delta20=delta['20'][i],delta23=delta['23'][i],average=avg[i]))
    lines[0].update(p=1.,adj_p=1.)
    for entry,(p,q) in zip(lines[1:],signflips(samples,469123,65535)):
        entry.update(p=p,adj_p=q)
    folder=RESEARCH/'results/v37'
    for tag,items in [('judge_against_v36d',lines),('judge_against_v36d_by_case',cases)]:
        with (folder/(tag+'.csv')).open('w',newline='')as dst:
            w=csv.DictWriter(dst,fieldnames=list(items[0]));w.writeheader();w.writerows(items)
    table=['| Submission | G++20 | vs v36d | G++23 | vs v36d | Mean change | 95% interval | W/L/T |','|---|---:|---:|---:|---:|---:|---:|---:|']
    for r in lines:
        if r['arm']=='v36d':
            table.append('| **v36d** | {total20:.5f} | — | {total23:.5f} | — | — | — | — |'.format(**r))
        else:
            table.append('| {arm} | {total20:.5f} | {delta20:+.5f} | {total23:.5f} | {delta23:+.5f} | {delta:+.5f} | {low:+.3f} to {high:+.3f} | {wlt} |'.format(**r))
    return table
if __name__=='__main__':print('\n'.join(paired()))
