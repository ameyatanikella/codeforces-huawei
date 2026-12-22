import csv,collections,sys
from official import *
o=load();m,s=ref(o);d=collections.defaultdict(dict)
for c,v,sd,y in csv.reader(open(sys.argv[1])):
    if float(y)>0:d[c,sd][v]=float(y)
vs=[('crowdA',['crowdA','crowdA_r2']),('relay915a',['relay915a_g23']),('memo915lean',['memo915lean_g23']),('sunangel',['sunangel_g23']),('v38_original',['v38_original_g23','v38_original_g23_r2','v38_original_g23_r3']),('v36d',['v36d_g23']),('v20',['v20'])]
print('each cell: judge / local change against Crowd, in points');tj=collections.Counter();tl=collections.Counter()
print('test'.ljust(5),' '.join(v[:13].rjust(15) for v,_ in vs))
for t in range(1,26):
    f='p%02d'%t;row=[]
    for v,k in vs:
        j=sum(o[x][t] for x in k)/len(k)-m[t];L=[q[v]-q['memo915crowd'] for (c,_),q in d.items() if c.split('/')[-1][:3]==f and v in q and 'memo915crowd' in q]
        l=sum(L)/len(L) if L else float('nan');row.append(f'{j:+.2f}/{l:+.2f}'.rjust(15));tj[v]+=j;tl[v]+=l
    print(f.ljust(5),' '.join(row))
print('total',' '.join(f'{tj[v]:+.2f}/{tl[v]:+.2f}'.rjust(15) for v,_ in vs))
