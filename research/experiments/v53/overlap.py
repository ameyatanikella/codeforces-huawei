# Per profile: how many agents' windows cover a position (max / mean), precedence count, and v38 points.
import sys,glob,csv
pts={r['file']:float(r['points']) for r in csv.DictReader(open('bin/cf_local/runs/b1217a/scores.csv')) if r['arm']=='v38_original'}
print('| prof | N | prec | width mean | cover max | cover mean | v38 |')
print('|---|---|---|---|---|---|---|')
for f in sorted(glob.glob('bin/cf_local/cases/s1217a/p*_s00_*.in')):
    t=open(f).read().split();n=int(t[0]);k=3+4*n+2*n*n;m=int(t[k]);k+=1+2*m
    W=[(int(t[k+2*i]),int(t[k+2*i+1])) for i in range(n)]
    cov=[0]*(n+2)
    for a,b in W: cov[a]+=1;cov[b+1]-=1
    c=0;cs=[]
    for p in range(1,n+1): c+=cov[p];cs.append(c)
    name=f.split('/')[-1]
    print(f'| {name[:3]} | {n} | {m} | {sum(b-a+1 for a,b in W)/n:.0f} | {max(cs)} | {sum(cs)/n:.0f} | {pts.get(name.replace(".in",".in"),0) or pts.get(name,0):.2f} |')
