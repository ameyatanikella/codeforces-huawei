"""Effects of randomized allocation on entry to and escape from local maxima.

One high-versus-low contrast per trajectory and phase, summarized over families.
The same trajectory contributes to several time windows and delayed measurements.
"""
import collections as co
import csv, math, statistics as st, sys
from pathlib import Path
from pairedc import read_panel
from cfbench import OUT, sha

NAMES = 'memory fan pair active block bath grant deep weak token heat placebo'.split()
PERIOD = [(0.06,.20),(.20,.48),(.48,.86),(.86,.96)]
OUTCOMES='immediate dquality dcost drisk delayed latequality latecost laterisk best latebest cpu accept repairs closures change new exposure'.split()
Point=co.namedtuple('Point','iteration assignment fraction time unit quality cost risk accepted calls closed moved new charge temp penalty best')

def difference(vals, signs):
    n1=sum(signs);n=len(signs)
    if min(n1,n-n1)<3:return None
    hi=sum(v for v,t in zip(vals,signs) if t)
    return hi/n1-(sum(vals)-hi)/(n-n1)

def summaries(data,n,quick=False):
    lag1,lag2=(16,32) if quick else (4,8)
    m=len(data)
    buf=co.defaultdict(list)
    for t in range(m-lag2+1):
        before,after=data[t:t+2]
        if not .06<=before.fraction<.96:continue
        band=next(j for j,(a,b) in enumerate(PERIOD) if a<=before.fraction<b)
        future=data[t+lag1:t+lag2]
        x=before.unit
        dq,dc,dr=( (after[k]-before[k])/x for k in (5,6,7))
        w=len(future)
        g,c,r=(sum(z[k]-before[k] for z in future)/(w*x) for k in (5,6,7))
        f=(after.best-before.best)/x
        late=sum(z.best-before.best for z in future)/(w*x)
        y=[dq+dc+dr,dq,dc,dr,g+c+r,g,c,r,f,late,1000*(after.time-before.time),after.accepted-before.accepted,after.calls-before.calls,after.closed-before.closed,after.moved/n,after.new/n,after.charge/n]
        assert len(y)==len(OUTCOMES)
        buf[band].append((int(before.assignment),y))
    for band,pairs in buf.items():
        cols=list(zip(*(s[1] for s in pairs)))
        for k,name in enumerate(NAMES):
            z=[a>>k&1 for a,_ in pairs]
            if min(sum(z),len(z)-sum(z))<3:continue
            estimates=[difference(v,z) for v in cols]
            yield dict(period=band,operation=name,nblocks=len(z),ntreated=sum(z),**dict(zip(OUTCOMES,estimates)))

def write(rows,dest):
    assert rows
    with Path(dest).open('w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]))
        w.writeheader()
        w.writerows(rows)

def collect(tag):
    plan,table=read_panel(tag)
    rows=[]
    blocks=co.Counter()
    for r in table:
        a=r['arm']
        if a not in {'p0','p1','p2','p3'}:continue
        file=OUT/'runs'/tag/(r['file']+'_'+a+'.err')
        assert sha(file)==r['log_sha']
        n=int(r['file'].split('_N')[-1])
        data=[]
        for line in file.read_text().splitlines():
            if not line.startswith('PULSE '):continue
            q=Point(*map(float,line.split()[1:]))
            assert q.iteration==len(data)*(8192 if a=='p3' else 32768)
            assert q.assignment.is_integer() and 0<=q.assignment<4096
            assert 0<=q.new<=q.moved<=n and q.charge>=0
            assert not data or q.best>=data[-1].best and data[-1].time<=q.time
            data.append(q)
        if r['status']=='OK' and n>=50:
            assert data, r
        blocks[a]+=len(data)
        for rec in summaries(data,n,a=='p3'):
            rows.append(dict(tag=tag,arm=a,profile=int(r['profile']),file=r['file'],**rec))
    print('sample count',dict(blocks))
    write(rows,'cfstat/'+tag+'_switches.csv')
    return rows

def report(tags):
    rows=sum((collect(tag)for tag in tags),[])
    out=[]
    b=co.defaultdict(lambda:co.defaultdict(list))
    for r in rows:
        b[r['arm'],r['period'],r['operation']][r['profile']].append(r)
    for (arm,band,op),groups in sorted(b.items()):
        rec=dict(arm=arm,period=band,operation=op,nprofile=len(groups),nfile=sum(map(len,groups.values())),
                 nblocks=sum(r['nblocks'] for x in groups.values() for r in x))
        for k in OUTCOMES:
            v=[st.fmean(q[k] for q in items) for items in groups.values()]
            rec[k]=st.fmean(v)
            rec[k+'_se']=st.stdev(v)/math.sqrt(len(v)) if len(v)>1 else float('nan')
        assert abs(rec['immediate']-sum(rec[j] for j in OUTCOMES[1:4]))<1e-7
        assert abs(rec['delayed']-sum(rec[j] for j in OUTCOMES[5:8]))<1e-7
        out.append(rec)
    write(out,'cfstat/'+'_'.join(tags)+'_pulses.csv')
    keys='immediate immediate_se delayed delayed_se latebest latebest_se cpu accept repairs closures change new'.split()
    print('arm period operation blocks',*keys)
    for r in out:
        print(*[r[k] for k in ['arm','period','operation','nblocks']],*[round(r[k],5) for k in keys])

if __name__=='__main__':report(sys.argv[1:])
