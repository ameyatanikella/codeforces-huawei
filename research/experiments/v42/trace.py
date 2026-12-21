"""Save the exact incumbent before the optional last pass in a separate diagnostic build."""
from front import change,root
from pathlib import Path
import sys,subprocess as sp,csv,statistics as st
b=Path('bin/v42_study')
results=Path('research/results/v42')
if len(sys.argv)==1:
    s=(b/'tail_readable.cpp').read_text()
    s=change(s,' bool exact=N<=10',' vector<int> initial;double startTail=-1;\n bool exact=N<=10')
    s=change(s,'   auto&b=lastBand;', '   initial=s.p;startTail=elapsed();\n   auto&b=lastBand;')
    s=change(s,' fputs(buf.c_str(),stdout);',''' fputs(buf.c_str(),stdout);
 double finish=elapsed();
 fprintf(stderr,"%.9f %.9f\\n",startTail,finish);
 for(int v:(initial.empty()?out:initial))fprintf(stderr,"%d ",v+1);''')
    (b/'tailtrace.cpp').write_text(s)
def analyze(tag):
    src=b/'tailfresh' if tag=='tailfresh' else Path('research/experiments/research_v20/bench_shadow_holdout')
    rows=list(csv.DictReader((results/(tag+'.csv')).open()))
    arms=list(dict.fromkeys(r['arm'] for r in rows))
    ref=arms.index('tailtrace')
    counts=[]
    with (results/(tag+'_trace.csv')).open('w') as dst:
        w=csv.writer(dst);w.writerow('name before after change ms'.split())
        for r in rows:
            if r['arm']!='tailtrace':continue
            base=b/tag/(r['name']+'.'+str(ref))
            t,q=Path(str(base)+'.log').read_text().splitlines()
            start,end=map(float,t.split())
            def score(p):
                out=sp.check_output([b/'scorer',src/(r['name']+'.in'),p],text=True)
                assert 'valid: yes' in out
                return float(out.split('points: ')[1])
            raw=Path(str(base)+'.before')
            raw.write_text(q+'\n')
            v=score(raw);z=score(Path(str(base)+'.out'))
            assert z>=v-1.e-9 and abs(z-float(r['score']))<1.e-9
            dt=1000*(end-start) if start>=0 else 0
            counts.append((z-v,dt))
            w.writerow([r['name'],v,z,round(z-v,10),round(dt,4)])
        d,t=zip(*counts)
        print(tag,len(d),'active',sum(x>0 for x in t),'wins',sum(x>1.e-9 for x in d),'delta',round(25*st.mean(d),6),'max',round(max(d),6),'ms',round(st.mean(t),2),round(max(t),2))
if __name__=='__main__':
    for arg in sys.argv[1:]:analyze(arg)
