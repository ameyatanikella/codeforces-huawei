"""The sign of the adjustment compared to operating the ring with no charge."""
import csv,statistics as st,collections as co
from pairedc import signflips,intervals
from contrasts import diff
def quantify(tag,base,arms=()):
 table=co.defaultdict(dict)
 for q in csv.DictReader(open(tag+'.csv')):
    table[q['file']][q['arm']]=q
 keys=sorted(next(iter(table.values())))
 assert all(sorted(x)==keys for x in table.values())
 if not arms:arms=sorted(set(keys)-{base})
 data=[];codes=[]
 for a in arms:
    rows=co.defaultdict(list)
    for k,row in table.items():
        rows[int(k.split('_')[1])].append(diff(row[a],row[base]))
    assert len(rows)==25
    effects=[list(map(st.fmean,zip(*rows[p]))) for p in sorted(rows)]
    net=[v[0]/25 for v in effects]
    codes.append(net)
    data.append(dict(arm=a,base=base,**dict(zip(('gain_all','quality','cost','risk'),map(st.fmean,zip(*effects)))),**intervals(net)))
 for x,(p,h)in zip(data,signflips(codes,1734271,8191)):x['p']=p;x['adjusted']=h
 data.sort(key=lambda r:-r['gain_all'])
 with open('cfstat/'+tag+'_exposure.csv','w')as f:
    w=csv.DictWriter(f,list(data[0]))
    w.writeheader();w.writerows(data)
 print(base,'total se quality cost risk adjP')
 for r in data:print(r['arm'],*[round(r[k],5)for k in ('gain_all','se','quality','cost','risk','adjusted')])
if __name__=='__main__':quantify('anncycle1','annulus:CHARGE=0')
