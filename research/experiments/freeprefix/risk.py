from pathlib import Path
import sys,statistics as st
d=Path('bin/freeprefix')/sys.argv[1]
cases=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_*.in'))
names=sorted({f.stem.split('_')[0] for f in d.glob('*.out')})
for profile in ('p03','p10','p23'):
 totals={k:[]for k in names}
 for f in [p for p in cases if p.name.startswith(profile)]:
  a=f.read_text().split();n=int(a[0]);j=3+4*n+n*n
  r=list(map(float,a[j:j+n*n]))
  for name in names:
   p=list(map(int,(d/(name+'_'+f.stem+'_12345.out')).read_text().split()))
   e=[r[(u-1)*n+v-1] for u,v in zip(p,p[1:])]
   totals[name].append([sum(e[i:i+124])for i in range(0,496,124)])
 for k,values in totals.items():print(profile,k,' '.join('%.3f'%st.mean(z) for z in zip(*values)))
