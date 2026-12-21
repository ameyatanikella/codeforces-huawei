"""Separate persistent credit from repeated draws and idle book-keeping."""
import collections as co, csv, sys, statistics as st
from factorc import read_panel, analyze
from cfbench import OUT, sha

def audit(tag):
    _,rows=read_panel(tag)
    sets=co.defaultdict(list)
    table=[]
    for r in rows:
        name=r['arm']
        if not name.startswith('rv') or r['status']!='OK':continue
        log=OUT/'runs'/tag/(r['file']+'_'+name+'.err')
        assert sha(log)==r['log_sha']
        record=[z.split()[1:]for z in log.read_text().splitlines() if z.startswith('RESERVE ')]
        if not record:
            assert int(r['file'].split('_N')[-1])<50
            continue
        assert len(record)==1
        epochs,n,k,a,lo,hi,idle=map(float,record[0])
        assert 0<=a<=k*6+.00001 and 0<=lo+hi<=n and 0<=idle<=n
        if name=='rv0':assert epochs==k==n==0
        if name=='rv3':assert a==k
        if name in ('rv2','rv3'):assert n==idle
        sets[name].append((epochs,n,k,a,lo,hi,idle))
        table.append(dict(arm=name,file=r['file'],profile=r['profile'],epochs=epochs,changes=n,observed=k,reserve=a,floor=lo,ceiling=hi,idle=idle))
    with open('cfstat/'+tag+'_capacity.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(table[0]));w.writeheader();w.writerows(table)
    print('arm histories periods updates mean_reserve floor_rate ceiling_rate activity')
    for name in sorted(sets,key=lambda a:int(a[2:])):
        g=sets[name]
        e,n,k,a,lo,hi,idle=map(sum,zip(*g))
        print(name,len(g),*[round(x,4)for x in(e/len(g),n/len(g),a/max(k,1),lo/max(n,1),hi/max(n,1),(n-idle)/max(n,1))])
    contrasts={'control':[('rv0','counter')],'reserve':[('rv1','rv0')],'renewal':[('rv1','rv2')],'fixed':[('rv1','rv3')],
               'cap':[('rv4','rv1')],'inverse':[('rv1','rv5')],'lagged':[('rv6','rv1')],'period':[('rv8','rv7')],
               'phase':[('rv12','rv11')],'weight':[('rv1','rv10')],'repayment':[('rv1','rv14')]}
    analyze(tag,contrasts)
if __name__=='__main__':audit(sys.argv[1])
