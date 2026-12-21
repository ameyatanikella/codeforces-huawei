from pathlib import Path
import collections as co,statistics as st
exec(Path('features.py').read_text().split("base=root/'train36'")[0])
def run(k):
 if int(k.split('_N')[1])<120:return []
 inp=root/k.split('_')[0]/(k+'.in')
 snap=root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.err')
 out=subprocess.check_output([root/'validation',max(d[k])[1],snap,'/dev/null'],stdin=inp.open('rb'),text=True)
 return [[k,*map(int,t.split())]for t in out.splitlines()]
with cf.ThreadPoolExecutor(7)as w,open('validation.csv','w')as f:
 rows=sum(w.map(run,[k for k in sorted(d) if k.startswith('study3')]),[])
 csv.writer(f).writerows(rows)
print('phase flip n, rerank, static, all, short, static trained, medium, small, early')
for a,b in [(0,0),(0,1),(1,0),(1,1),(2,0),(2,1)]:
 u=[z[4:]for z in rows if z[3]>=24 and z[2]==b and ((z[1]>=4 if a==2 else 1<=z[1]<4 if a else not z[1]))]
 for k in (1,5,12,24):print(a,b,len(u),k,*[round(100*sum(x<=k for x in v)/len(v),1)for v in zip(*u)])
