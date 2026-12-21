"""Check cooling trajectories and compare the original and opposite clocks."""
import collections
import csv
import math
import statistics as st
import sys
from pathlib import Path
from factorc import analyze, read_panel
from cfbench import OUT, sha

def extract(row, directory):
    if not row['arm'].startswith('w') or row['status']!='OK':return
    log=directory/(row['file']+'_'+row['arm']+'.err')
    assert sha(log)==row['log_sha']
    labels={k:[s.split()[1:] for s in log.read_text().splitlines() if s.startswith(k+' ')] for k in ('WARP','LOOP')}
    if not labels['LOOP']:
        assert not labels['WARP'] and int(row['file'].split('_N')[-1])<50
        return
    assert len(labels['LOOP'])==len(labels['WARP'])==1
    iterations=int(labels['LOOP'][0][0])
    a,b,c,d,lo,hi,trigger,count=map(float,labels['WARP'][0])
    assert 0<=a<=b<=c<=d<=1 and all(math.isfinite(x)for x in (lo,hi,trigger))
    assert count==math.ceil(iterations/16384)
    assert count>8 and 0<lo<=hi<=math.exp(.84*.65+.48)+1e-6
    assert .13-1e-6<=trigger<=.469+1e-6
    for i,at in enumerate((a,b,c,d),1):
        # Observed at the first 256-trial check after each wall-time threshold.
        t=i/5
        assert at>=t-.60*t*(1-t)-1e-6
        assert at<=t+.60*t*(1-t)+.018, (row['arm'],row['file'],at)
        if row['arm'] in ('w0','w10'):
            assert t-1e-6<=at<t+.018
    if row['arm']=='w12': assert abs(trigger-.245)<1e-6
    elif row['arm'] not in ('w9','w10','w11'):assert abs(trigger-.469)<1e-6
    if row['arm'] in ('w0','w10'):assert hi==lo==1.
    return dict(arm=row['arm'],file=row['file'],profile=row['profile'],p20=a,p40=b,p60=c,p80=d,minimum=lo,maximum=hi,trigger=trigger,samples=int(count))

def report(tag):
    _,rows=read_panel(tag)
    directory=OUT/'runs'/tag
    data=[x for row in rows if (x:=extract(row,directory))]
    with Path('cfstat',tag+'_clock.csv').open('w',newline='')as out:
        w=csv.DictWriter(out,list(data[0]))
        w.writeheader()
        w.writerows(data)
    groups=collections.defaultdict(list)
    for x in data:groups[x['arm']].append(x)
    cols=list(data[0])[3:]
    print('arm n',*cols)
    for arm in sorted(groups,key=lambda s:int(s[1:])):
        g=groups[arm]
        print(arm,len(g),*[round(st.fmean(x[k]for x in g),5)for k in cols])
    contrasts={'idle':[('w0','counter')],'opposite':[('w1','w6')],'duration':[('w1','w5')],
       'constant_slope':[('w7','w8')],'trigger':[('w9','w1'),('w10','w0'),('w11','w4')],
       'fixed_early':[('w12','w2')],'central':[('w4','w0'),('w11','w10')],
       'online_vs_central':[('w1','w4'),('w9','w11')]}
    analyze(tag,contrasts)

if __name__=='__main__':report(sys.argv[1])
