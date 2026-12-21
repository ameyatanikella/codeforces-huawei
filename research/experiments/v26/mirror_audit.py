import os,subprocess,sys,statistics as st,math,csv,collections,random
from pathlib import Path
b=Path(os.environ['BINDIR'])
p=Path(sys.argv[1]) if len(sys.argv)>1 else b/'mapped'
r=collections.defaultdict(dict)
for x in csv.DictReader(open('mirror.csv')):
 assert x['valid']=='1' and not x['log']
 a=x['arm'];o=x['family'];f=Path(x['file'])
 g=p/(f.stem+'_'+o+'_'+a+'.out')
 out=b/'mapped.out'
 out.write_text(' '.join(g.read_text().split()[::-1])+'\n')
 z=subprocess.check_output([b/'score',b/('direct' if o=='mirror'else 'mirror')/f,out],text=True)
 d=dict(t.split(': ',1)for t in z.splitlines()if ': ' in t)
 assert d['valid']=='yes' and d['cost']==x['cost']+' / '+x['B'] and d['gain']==x['G'] and d['risk']==x['E'] and abs(float(d['points'])-float(x['points']))<2.e-10
 r[f.name][o,a]=float(x['points'])
assert len(r)==25 and all(len(z)==10 for z in r.values())
print('cross-scores verified',sum(len(z)for z in r.values()))
for a in ['v20','v25','v26','noCredit','noRepair']:
 z=[(m['direct',a],m['mirror',a])for m in r.values()]
 print(a,'direct,reverse,averaged,hindsight gap', *(round(sum(i),5)for i in zip(*z)),round(sum((x+y)/2 for x,y in z),5),round(sum(abs(x-y)/2 for x,y in z),5))
 if a=='v26':continue
 diffs=[.5*(m['direct','v26']+m['mirror','v26']-m['direct',a]-m['mirror',a]) for m in r.values()]
 rng=random.Random(3321)
 samples=sorted(sum(rng.choices(diffs,k=len(diffs))) for _ in range(10000))
 print('delta v26',round(sum(diffs),5),'SE',round(5*st.stdev(diffs),4),'95%',round(samples[249],4),round(samples[9749],4),'W/L',sum(x>0 for x in diffs),sum(x<0 for x in diffs))
