"""How often does a directed displacement actually relieve the window load?"""
import collections as co, csv, sys,statistics as st
from factorc import read_panel,analyze
from cfbench import OUT,sha

def summarize(tag):
    _,rows=read_panel(tag)
    sets=co.defaultdict(list)
    table=[]
    for r in rows:
        if not r['arm'].startswith('co') or r['arm']=='counter' or r['status']!='OK':continue
        log=OUT/'runs'/tag/(r['file']+'_'+r['arm']+'.err')
        assert sha(log)==r['log_sha']
        rec=[s.split()[1:]for s in log.read_text().splitlines() if s.startswith('JUMP ')]
        if not rec:
            assert int(r['file'].split('_N')[-1])<50
            continue
        assert len(rec)==1
        q,p,v,m,f,t=map(int,rec[0])
        assert p>=v>=m>=f>=0 and m<=q and t>=2*m
        sets[r['arm']].append((q,p,v,m,f,t))
        table.append(dict(arm=r['arm'],file=r['file'],profile=r['profile'],calls=q,probes=p,candidates=v,moves=m,reduced=f,span_sum=t))
    with open('cfstat/'+tag+'_pivots.csv','w',newline='')as out:
        writer=csv.DictWriter(out,list(table[0]));writer.writeheader();writer.writerows(table)
    print('arm trajectories calls options_per_call moves relief_fraction mean_span')
    for arm in sorted(sets,key=lambda a:int(a[2:])):
        g=sets[arm]
        q,p,v,m,f,t=[sum(x) for x in zip(*g)]
        print(arm,len(g),*[round(x,5)for x in (q/len(g),p/max(q,1),m/len(g),f/max(m,1),t/max(m,1))])
    contrasts={'aim_vs_free':[('co1','co2')],'aim_vs_reverse':[('co1','co5')],
     'directed_vs_length':[('co1','co3')],'single':[('co1','co7')],
     'active_vs_idle':[('co1','co0')],'severity':[('co4','co1')],'sparse':[('co6','co1')]}
    analyze(tag,contrasts)

if __name__=='__main__':summarize(sys.argv[1])
