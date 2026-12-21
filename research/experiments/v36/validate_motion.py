"""Check the five-input prior and actual opportunity on new physical instances."""
import math,csv,json,statistics as st,collections as co
from opportunity import order,separation
from mechanisms import coef,predict,features,CORE
from pairedc import read_panel
from cfbench import OUT,sha
from cfbench.effects import components
from pathlib import Path

def study(tag,baseline='v26b',comp='v27b'):
    plan,rows=read_panel(tag);d=co.defaultdict(dict)
    for r in rows:d[r['file']][r['arm']]=r
    inputs=OUT/'cases'/Path(plan['inputs']).name
    cfg=json.loads((inputs/'manifest.json').read_text())['config']
    groups={r['profile']:r.get('slot',r['profile'])for r in cfg['profiles']}
    result=[]
    for k,rec in d.items():
        a,b=rec[comp],rec[baseline];p=inputs/(k+'.in');n=int(k.split('_N')[-1])
        if n<200:continue
        assert sha(p)==a['input_sha']==b['input_sha']
        z=features(p);x=predict(z,coef,CORE)
        if a['status']!='OK'or b['status']!='OK':
            raise ValueError('Explicitly account for missing outputs')
        m=separation(order(tag,a),order(tag,b)); y=math.log1p(m['meanopen'])
        meta=dict(tag=tag,file=k,cluster=groups[int(a['profile'])],n=n,
                prior=x,real=y,error=y-x,**z,**m)
        pairs=[('matched',comp,baseline)]
        if 'v17q'in rec:pairs.extend([('time','v17','v17q'),('earlier','v17','v4'),('newer','v27b','v20cf')])
        for key,c,d0 in pairs:
            vals=components(rec[c],rec[d0])
            for name,val in zip(('', '_gain','_cost','_risk','_failure'),vals):meta[key+name]=val
        result.append(meta)
    return result

def report(data,path):
    with open(path,'w',newline='')as f:
        w=csv.DictWriter(f,list(data[0]));w.writeheader();w.writerows(data)
    groups={r['cluster'] for r in data}
    def corr(q,a,b):return st.correlation([r[a]for r in q],[r[b]for r in q])
    r=corr(data,'real','prior')
    loo=[corr([v for v in data if v['cluster']!=i],'real','prior')for i in groups]
    print('inputs, profiles, correlation, worst leave-one-out, abs_error, rms_error, bias, size_only')
    print(len(data),len(groups),*[round(x,5)for x in (r,min(loo),st.fmean(abs(q['error'])for q in data),math.sqrt(st.fmean(q['error']**2 for q in data)),st.fmean(q['error']for q in data),corr(data,'real','size'))])
    keys=['n','prior','meanopen','headroom','changes','matched','matched_gain','matched_cost','matched_risk']
    if 'time'in data[0]:keys+=['time','time_gain','time_cost','time_risk','earlier','newer']
    print('bin N',*keys)
    for j,(l,u)in enumerate(((-100,.9),(.9,1.27),(1.27,1.65),(1.65,100))):
        group=[q for q in data if l<=q['prior']<u]
        if group:print(j,len(group),*[round(st.fmean(q[k]for q in group),5)for k in keys])
    if 'time'in data[0]:
        print('signed correlations of old solver effects vs predicted displacement',*[round(corr(data,k,'prior'),5)for k in ('time','earlier','newer')])
if __name__=='__main__':
    import sys
    tag=sys.argv[1] if len(sys.argv)>1 else 'mix03'
    arm=sys.argv[2:] if len(sys.argv)>2 else []
    report(study(tag,*arm),'cfstat/'+tag+'_movement'+('_'+'_'.join(arm)if arm else '')+'.csv')
