from pathlib import Path
import os,sys,subprocess as sp,concurrent.futures as cf,csv
b=Path('bin/crest914')
s=(b/'harvest.cpp').read_text().replace('    w.apply(cur,rng,TL*.925);','''    {
     FILE *warm=fopen(getenv("WARM"),"r");auto p=cur.p;
     for(int j=0;j<N;j++){int y=0;if(fscanf(warm,"%d",&y)!=1)abort();p[mirrored?N-1-j:j]=y-1;}
     fclose(warm);if(!validOrder(p)||fullCost(p)>B)abort();
     cur.init(p);BEST=cur;BEST_F=cur.F();
     for(int j=0;j<N;j++)rerank(cur,j);
     refreshValues(cur);refreshBad(cur);prepareIncoming();
    }''').replace('harvest(cur,rng,TL*.98);','harvest(cur,rng,elapsed()+.155);').replace('  State s=BEST.p.empty()?cur:BEST;','  State s=BEST.p.empty()?cur:BEST;')
(b/'isolated.cpp').write_text(s)
sp.run(['g++-16','-O3','-march=native','-std=c++23',b/'isolated.cpp','-o',b/'isolated'],check=True)
cases=[p for p in sorted(Path('bin/stride/coast100').glob('p*_s0[01]*in')) if int(p.stem.split('N')[1])>=50]
def run(job):
 p,j=job
 out=b/(p.stem+'.iso'+str(j));warm=b/('qualify_'+p.stem+'_1.out')
 with p.open() as f,out.open('w') as o: sp.run([b/'isolated'],stdin=f,stdout=o,env=dict(os.environ,ROUTE_TL='.1',WARM=str(warm),MODE=str(j)),check=True)
 def score(x):return float(sp.check_output(['bin/scorer',p,x]).split()[-1])
 return p.stem,j,score(out)-score(warm)
with cf.ThreadPoolExecutor(6) as ex,open('research/experiments/crest914/isolated.csv','w') as f:
 w=csv.writer(f);w.writerow(['case','plan','delta'])
 for a in ex.map(run,[(p,j) for p in cases for j in range(1,5)]): w.writerow(a);f.flush()
