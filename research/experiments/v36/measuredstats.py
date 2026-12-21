"""Compare theoretical and observed estimates, then test factorial contrasts."""
import itertools,sys,math,csv,statistics as st,collections as co
from pathlib import Path
from factorc import analyze,read_panel
from cfbench import OUT,sha
from mechanisms import features,predict,coef,CORE

def contrasts():
    out={}
    for i,name in enumerate(('price','cooling','refresh')):
        def arm(p,k):
            z=list(p);z.insert(i,k)
            return 'm'+''.join(map(str,z))
        out[name]=[(arm(p,1),arm(p,0)) for p in itertools.product(range(2),repeat=2)]
    out['all_vs_idle']=[('m111','m000')]
    out['live_vs_static']=[('m111','m_static')]
    out['pred_vs_size']=[('m111','m_size')]
    out['pred_vs_constant']=[('m111','m_fixed')]
    out['pred_vs_flip']=[('m111','m_reverse')]
    out['no_contact_vs_base']=[('m_simple','adjusted')]
    out['idle_cost']=[('m000','counter')]
    return out

def audit(tag):
    plan,rows=read_panel(tag)
    values={}
    stats=co.defaultdict(list)
    table=[]
    for r in rows:
        if not r['arm'].startswith('m'):continue
        file=r['file'];n=int(file.split('_N')[-1])
        if n<50:continue
        if file not in values:
            p=Path(plan['inputs'])/(file+'.in')
            if not p.is_file():p=OUT/'cases'/Path(plan['inputs']).name/(file+'.in')
            assert sha(p)==r['input_sha']
            values[file]=predict(features(p),coef,CORE)
        f=OUT/'runs'/tag/(file+'_'+r['arm']+'.err')
        assert sha(f)==r['log_sha']
        line=[q for q in f.read_text().splitlines()if q.startswith('MOTION ')]
        if not line and r['status']!='OK':continue
        assert len(line)==1,r
        a,b,c,k,total=map(float,line[0].split()[1:])
        assert abs(a-values[file])<1e-6
        expected=-.18+.47*a+.65*math.log1p(total/k) if k==7 else a
        assert abs(b-expected)<1e-6
        assert abs(c)<=1 and 0<=k<=7 and total>=0
        stats[r['arm']].append((a,b,c,k,total))
        table.append(dict(file=file,arm=r['arm'],profile=r['profile'],n=n,prior=a,estimate=b,setting=c,count=k,movement=total))
    with open('cfstat/'+tag+'_motion.csv','w',newline='')as w:
        writer=csv.DictWriter(w,list(table[0]))
        writer.writeheader();writer.writerows(table)
    print('arm n mean_estimate mean_intensity observations')
    for a,v in sorted(stats.items()):
        print(a,len(v),*[round(st.fmean(r[k] for r in v),3)for k in [1,2,3]])
if __name__=='__main__':
    tag=sys.argv[1]
    audit(tag)
    analyze(tag,contrasts())
