import sys,statistics as st
from panel import *
tag=sys.argv[1]
def scan():
    ans=[]
    for case,row in read(tag).items():
        if 'meter' not in row:continue
        p=B/tag/(case.replace('/','_')+'_meter.log')
        t=p.read_text().splitlines()
        if not t or 'anneal' not in t[-1]:continue
        raw=[list(map(float,x.split()))for x in t[:-1] if len(x.split())==21]
        if len(raw)<20:continue
        points=float(row['meter']['points'])
        ans.append((raw,points,float(t[-1].split()[1])))
    print('runs',len(ans),'mean post gain/25',round(25*st.mean(v-p for r,v,p in ans),3))
    print('p  stepsM  accept% rawGap   T    debts ln(C)    rootsK  turns  success% inspected checked% undo% fan%')
    for i in range(1,20):
        data=[]
        for r,points,anneal in ans:
            a,z=r[i-1],r[i]
            f,it,ac,y,b,T,un,pressure,c,tries,expanded,turned,ok,vis,checked,accept,back,total,removed,fan,quick=[q-w for q,w in zip(z,a)]
            data.append([z[1]/1e6,100*ac/max(it,1),25*(points-z[3]),z[5],z[6],z[8],tries/1e3,turned/max(tries,1),100*ok/max(tries,1),vis/max(1,turned),100*checked/max(1,vis),100*back/max(1,turned),100*fan/max(1,it)])
        print(f'{i*5:02}',*(f'{q:.3f}'for q in map(st.mean,zip(*data))))
scan()
