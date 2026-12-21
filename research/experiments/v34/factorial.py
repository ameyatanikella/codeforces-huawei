"""Fixed annealing iterations. Compare four feature settings after the same prefix."""
import subprocess as sp,os,csv,statistics as st,concurrent.futures as cf
from pathlib import Path
b=Path(os.environ['BINDIR'])
s=Path('release.cpp').read_text()
i=s.index('#if defined(_WIN32)');j=s.index('struct RNG',i)
s=s[:i]+'''static long nCalls=0;
static double elapsed(){return double(++nCalls)/72000.;}
'''+s[j:]
s=s.replace('const double TL=atof(envs("ROUTE_TL","4.75"));','const double TL=1.;')
s=s.replace('const double level=.09,when=.52','const double level=.09,when=getenv("MARK")?.52:2.')
s=s.replace('const double onset=.53,part=.25','const double onset=getenv("DELAY")?.53:2.,part=.25')
i=s.index('   cur=BEST.p.empty()?cur:BEST;\n   int loops=0;')
j=s.index(' const vector<int>&out=BEST.p.empty()',i)
s=s[:i]+'''  }
 }
''' +s[j:]
needle='   double frac=(t-start)*invDur;fraction=frac;'
assert s.count(needle)==1
s=s.replace(needle,needle+'''
   if(iters==0)fprintf(stderr,"start %ld ",nCalls);
   if(frac>.510&&frac<=.510+invDur/72000.){
    unsigned long long h=rng.s;
    for(int i:s.p)h=h*1009+i+1;
    for(int i:BEST.p)h=h*977+i+1;
    fprintf(stderr,"%ld %llu ",iters,h);
   }''')
s=s.replace(' closeWindows();\n offerBest(s);',' fprintf(stderr,"%ld",iters);\n closeWindows();\n offerBest(s);')
Path('count.cpp').write_text(s)
sp.run(['g++','-O3','-march=native','-std=c++20','count.cpp','-o',b/'count'],check=True)
root=b/'factor';root.mkdir(exist_ok=True)
def job(x):
 p,m=x
 env={k:v for k,v in os.environ.items()if k not in ['MARK','DELAY','ROUTE_RNG']}
 if m&1:env['MARK']='1'
 if m&2:env['DELAY']='1'
 q=sp.run([b/'count'],env=env,stdin=p.open(),text=True,capture_output=True,check=True,timeout=15)
 out=root/(p.stem+'_'+str(m)+'.out');out.write_text(q.stdout)
 z=dict(x.split(': ',1)for x in sp.check_output([b/'score',p,out],text=True).splitlines()if ': 'in x)
 assert z['valid']=='yes'
 t=q.stderr.split()
 assert len(t)==5,(p,t)
 return [p.name,m,z['points'],*t[1:]]
ps=sorted((b/'dev').glob('*.in'))
with cf.ThreadPoolExecutor(8)as e,open('factor.csv','w')as f:
 w=csv.writer(f);w.writerow('input mask points start fork hash end'.split())
 results=list(e.map(job,[(p,m)for p in ps for m in range(4)]))
 w.writerows(results)
assert len({(r[0],*r[3:]) for r in results})==len(ps)
print('matched prefix and iteration counts on',len(ps),'quadruples')
for m in [1,2,3]:
 diffs=[float(a[2])-float(q[2])for a,q in zip(results[m::4],results[::4])]
 print(m,round(25*st.mean(diffs),5),round(25*st.stdev(diffs)/len(diffs)**.5,5),sum(x>0 for x in diffs),sum(x<0 for x in diffs))
