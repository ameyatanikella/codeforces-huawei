"""Independent physical-budget diagnostic. Apply only to archived training inputs.

The original family selection and held-out tests are kept intact. This optional
variant identifies candidates with enough headroom to match the old v20 level.
"""
import csv, json, math, statistics as st
from collections import defaultdict
from catalog import OUT,CF,RESEARCH,training_run,features,official,sha
from fit import criterion,noise_pair,targets_noise

def level(rows,prev,s):
    return [r['level']*math.exp(r['frac']*(1-prev/s))for r in rows]

def invert(rows,s0,target):
    a,b=1.003,3.4
    for _ in range(48):
        m=(a+b)/2
        if st.fmean(level(rows,s0,m))>target:b=m
        else:a=m
    return round((a+b)/2,7)

def study():
    assert OUT.name=='historical'
    data=training_run('mix03')
    noise=noise_pair('mix03','repeat03')
    tnoise=targets_noise()
    target={k:features(r) for k,r in official().items()}
    choices=defaultdict(list)
    for i,(family,rows) in data.items():
        slot=family['slot'];t=target[slot]
        loss=criterion(family,rows,t,(noise[i],tnoise[slot]))
        s0=family['params']['slack']
        s=invert(rows,s0,t['level'])
        levels=level(rows,s0,s)
        bias=math.log(st.fmean(levels)/t['level'])
        se=st.stdev(levels)/math.sqrt(len(levels))/t['level']
        # The first term discourages unreachable targets. The second
        # measures the precision of the achievable mean score. The
        # last term discourages large changes in token price.
        penalty=(bias/.018)**2+.25*(se/.025)**2+.33*(math.log(s/s0)/.35)**2
        spec=family.copy()
        spec['profile']=slot
        spec['params']=dict(family['params'],slack=s)
        record=dict(profile=slot,family=family['family'],n=family['n'],choice=i,
            initial=loss,penalty=penalty,final=loss+penalty,previous=s0,slack=s,
            target=t['level'],level=st.fmean(levels),relative_se=se)
        choices[slot].append((loss+penalty,i,spec,record))
    assert set(choices)==set(range(1,26))
    analysis=[];result=[]
    for slot in sorted(choices):
        best=min(choices[slot])[1]
        for _,i,spec,r in sorted(choices[slot]):
            analysis.append(dict(chosen=int(i==best),**r))
            if i==best:result.append(spec)
    assert len(result)==25
    return dict(engine='physical',profiles=result,format=1),analysis

def write(name,raw):
    if name.is_file():
        if name.read_text()!=raw:raise FileExistsError(name)
    else:
        with name.open('x')as f:f.write(raw)
if __name__=='__main__':
    import io
    config,table=study()
    path=CF/'families_residual.json'
    write(path,json.dumps(config,sort_keys=True,indent=2)+'\n')
    s=io.StringIO()
    w=csv.DictWriter(s,list(table[0]),lineterminator='\n')
    w.writeheader();w.writerows(table)
    write(RESEARCH/'results/cf_local/family_sensitivity.csv',s.getvalue())
    prev=json.loads((CF/'families_lock.json').read_text())['profiles']
    print('Diagnostics only',sha(path))
    changes=[(a['profile'],a['family'],b['family'])for a,b in zip(prev,config['profiles'])if a['family']!=b['family']]
    print(len(changes),'differences',changes)
    print('training absolute mean error',st.mean(abs(x['target']-x['level'])for x in table if x['chosen']))
