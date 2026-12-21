"""Predefined interval and side contrasts with per-input work and score components."""
from factorc import analyze, read_panel, st, csv, sys
from cfbench import OUT, sha
from collections import defaultdict
tag=sys.argv[1]
p,records=read_panel(tag)
metrics=defaultdict(list);rows=[]
def safeavg(q):return st.fmean(q)if q else 0.
def ratio(x,y):return sum(x)/sum(y) if sum(y)>0 else 0.
for r in records:
    if r['status']!='OK' or r['arm'].startswith('v'):continue
    f=OUT/'runs'/tag/(r['file']+'_'+r['arm']+'.err')
    assert sha(f)==r['log_sha']
    q={x.split()[0]:list(map(float,x.split()[1:]))for x in f.read_text().splitlines() if x.strip()}
    if "LOOP"not in q:continue
    it,ok,starts,chains,success,sec=q['LOOP']
    name=r['arm']
    calls=moves=beyond=legal=0
    if name=='partc':
        calls,anchor,trials,pay,moves,first,legal,gain=q['PARTITION']
        beyond=moves
    if name[0]=='q':
        calls,opened,trials,completed,moves,single,double,triple,legal,charged=q['DIVIDE']
        assert sum(q['FORWARD'][:2])==moves
        beyond=double+triple
    if name[0]=='j':
        calls,ports,trials,allowed,both,one,good,records_,repaid=q['PIVOT']
        moves=both+one
        beyond=both
    if name[0]=='r':
        calls,moves,one,two,three,legal,best=q['INTERVAL']
        assert moves==one+two+three
        beyond=two+three
    row=dict(arm=name,file=r['file'],profile=r['profile'],starts=starts,chains=chains,
        closed=success,trials=it,accepted=ok,clock=sec,calls=calls,moves=moves,combined=beyond)
    rows.append(row);metrics[name].append(row)
with open('cfstat/'+tag+'_usage.csv','w',newline='')as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
print('arm n chain relative to studyc, success, trials ratio, calls, changed, combined')
for name,values in sorted(metrics.items()):
    sums=lambda label,key:[r[key]for r in metrics[label]]
    print(name,len(values),*[round(r,5)for r in (ratio(sums(name,'chains'),sums('studyc','chains')),
       ratio(sums(name,'closed'),sums(name,'chains')),ratio(sums(name,'trials'),sums('studyc','trials')),
       *[safeavg(sums(name,key))for key in ['calls','moves','combined']])])
ct={"overhead":[("studyc","v36c")],"guidance":[("mappedc","studyc")],"pair":[("partc","studyc")],
    "ordered":[("q1","q2")],"symmetric":[("q3","q2")],"many":[("q2","partc")],
    "pivot_modes":[("j1","j2")],"pivot_timing":[("j3","j1")]}
for letter in 'qjr':
    ct[letter+'_active']=[(letter+str(i),'studyc')for i in (1,2,3)]
    ct[letter+'_release']=[(letter+str(i),'v36c')for i in (1,2,3)]
analyze(tag,ct)
