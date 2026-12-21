"""Audit closure and exact per-score components for stable splits."""
from collections import defaultdict
import statistics as st,csv
from factorc import analyze,read_panel
from cfbench import OUT,sha
tag='divide01'
p,x=read_panel(tag)
items=defaultdict(list)
records=[]
for r in x:
    if r['status']!='OK' or not r['arm'].startswith('b'):continue
    f=OUT/'runs'/tag/(r['file']+'_'+r['arm']+'.err')
    assert sha(f)==r['log_sha']
    v={k.split()[0]:k.split()[1:]for k in f.read_text().splitlines()if k.strip()}
    if 'PARTITION'not in v:continue
    value=list(map(int,v['PARTITION']))
    draws,anchors,trials,pay,hit,better,legal,helped=value
    assert draws>=hit>=max(better,legal,helped)and trials>=pay>=hit and trials>=anchors
    rec=dict(file=r['file'],arm=r['arm'],profile=r['profile'],**dict(zip('draws anchors trials pay hit better legal helped'.split(),value)))
    records.append(rec);items[r['arm']].append(value)
with open('cfstat/'+tag+'_partition.csv','w',newline='')as f:
    w=csv.DictWriter(f,list(records[0]));w.writeheader();w.writerows(records)
print('name samples draws anchors trials pricechecks hit positive legal helped')
for k,y in sorted(items.items()):print(k,len(y),*[round(st.fmean(v),1)for v in zip(*y)])
effects={'enabled':[('b1','b0')],'idle':[('b0','counter')]}
for i,k in enumerate(('absolute_rank','random','other_list','jitter','exhaustive','frequency','greedy','late','wide'),2):
    effects['primary_vs_'+k]=[('b1','b'+str(i))]
analyze(tag,effects)
