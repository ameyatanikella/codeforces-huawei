"""Show which moves the general stable partition search actually makes."""
import csv,statistics as st
from collections import defaultdict
from cftrial import OUT,sha
from factorc import analyze,read_panel
tag='split01'
plan,rows=read_panel(tag)
stats=defaultdict(list);records=[]
labels='calls opened trials completed won simple quartet multiple feasible charge'.split()
for r in rows:
    if not r['arm'].startswith('s') or r['status']!='OK':continue
    f=OUT/'runs'/tag/(r['file']+'_'+r['arm']+'.err')
    assert sha(f)==r['log_sha']
    q={x.split()[0]:x.split()[1:]for x in f.read_text().splitlines()if x.strip()}
    if 'DIVIDE'not in q:continue
    values=list(map(int,q['DIVIDE']))
    draws,opened,trials,completed,hit,simple,pair,triple,legal,helped=values
    assert draws>=opened>=hit>=max(legal,helped) and trials>=completed>=hit and hit==simple+pair+triple
    records.append(dict(arm=r['arm'],file=r['file'],profile=r['profile'],**dict(zip(labels,values))))
    stats[r['arm']].append(values)
with open('cfstat/'+tag+'_events.csv','w',newline='')as f:
    w=csv.DictWriter(f,list(records[0]));w.writeheader();w.writerows(records)
print('arm n',*labels)
for a,x in sorted(stats.items()):print(a,len(x),*[round(st.fmean(v),1)for v in zip(*x)])
contrasts={'enabled':[('s1','s0')],'idle':[('s0','counter')],'general':[('s1','binary')]}
for i,name in enumerate('absolute random table perturb inner small large plain late smallspan'.split(),2):
    contrasts['base_vs_'+name]=[('s1','s'+str(i))]
analyze(tag,contrasts)
