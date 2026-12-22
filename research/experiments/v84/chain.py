from pathlib import Path
import subprocess as sp,concurrent.futures as cf,csv,random
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace("static bool chainStep(","static long nChain=0;\nstatic bool chainStep(").replace(' int old=w.before(m);\n oldKey',' ++nChain;\n int old=w.before(m);\n oldKey')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE84"))fprintf(stderr,"%ld %ld %ld\\n",iters,nChain,accepted);
 BADN=0;
}''')
Path('bin/ref84.cpp').write_text(s)
sp.run('clang++ -O3 -march=native -std=c++23 bin/ref84.cpp -o bin/ref84'.split(),check=True)
src=Path('research/experiments/v56/panel.py').read_text()
src=src.replace("'ctl56_v38_original'","'ref84'").replace("with f.open() as a,p.open('w') as b:sp.run",'''with f.open() as a,p.open('w') as b, p.with_suffix(".trace").open('w') as c:sp.run''').replace("stdin=a,stdout=b,env=","stdin=a,stdout=b,stderr=c,env=").replace("'ROUTE_TL':'2'", "'TRACE84':'1','ROUTE_TL':'2'")
exec(src)
for arm in ['base','repeat','live']:
 stats=[list(map(int,f.read_text().split())) for f in sorted(dest.glob(arm+'_*.trace'))]
 print(arm,*map(sum,zip(*stats)))
