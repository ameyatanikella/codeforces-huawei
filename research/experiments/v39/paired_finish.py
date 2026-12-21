"""Replay the final two searches from one live incumbent and random state.
The extra clock allowance belongs only to this diagnostic. Never use its
elapsed times as release measurements or combine its answers by score.
"""
from pathlib import Path
import csv,subprocess,sys
from collections import defaultdict
from statistics import mean
from report import ci,read,root
base=Path('bin/v39_study')
if sys.argv[1]=='build':
    s=(base/'paired_readable.cpp').read_text()
    i=s.index('    w.apply(cur,rng,TL*.98);')
    j=s.index(' const vector<int>&out=',i)
    s=s[:i]+r'''    double duration=TL-elapsed();
    static Band single;
    single.both=0;
    auto startRng=rng;
    State origin=BEST;
    vector<int> results[5];
    results[0]=origin.p;
    // Whether the two-way search goes first is independent of its score.
    for(int turn=0;turn<2;turn++){
     int id=turn^(int(startRng.s)&1);
     BEST=origin;BEST_F=origin.F();rng=startRng;
     State z=origin;
     double end=elapsed()+duration;
     (id?w:single).apply(z,rng,end-TL*.02);
     z=BEST;
     polish(z,end-.006*TL);
     if(elapsed()<end){z=BEST;polish(z,end);}
     results[1+id*2]=BEST.p;
     if(elapsed()<end-.001){
      z=BEST;
      w.apply(z,rng,end);
     }
     results[2+id*2]=BEST.p;
    }
    for(auto &p:results){
     for(int u:p)fprintf(stderr,"%d ",u+1);
     fprintf(stderr,"\n");
    }
    BEST.init(results[4]);BEST_F=BEST.F();
   }else{
    State z=BEST.p.empty()?cur:BEST;
    polish(z,TL*.994);
    if(!BEST.p.empty()&&elapsed()<TL){z=BEST;polish(z,TL);}
   }
  }
 }
'''+s[j:]
    (base/'paired_finish.cpp').write_text(s)
    sys.exit(0)
tag=sys.argv[1]
arms=['start','single','single_extra','double','double_extra']
rows=[]
for t in read(tag):
    if t['arm']!='paired_finish':continue
    assert not int(t['status'])
    name=t['name']
    f=base/'dev'/(name+'.in')
    contents=(base/tag/(name+'.2.log')).read_text().splitlines()
    score=[]
    if not contents:
        assert int(name.split('_N')[1])<50
        score=[float(t['score'])]*5
    else:
        assert len(contents)==5
        for order in contents:
            out=base/'verify_finish.out'
            out.write_text(order+'\n')
            answer=subprocess.run([base/'scorer',f,out],capture_output=True,text=True,check=True)
            score.append(float(dict(s.split(': ',1) for s in answer.stdout.splitlines())['points']))
    assert score[-1]==float(t['score']) and score[2]>=score[1]>=score[0] and score[4]>=score[3]>=score[0]
    rows.append([name,t['profile']]+score)
assert len(rows)==100
with (root/'finish_scores.csv').open('w') as out:
    w=csv.writer(out)
    w.writerow(['name','profile']+arms)
    w.writerows(rows)
for i,j in ((1,0),(3,0),(2,1),(4,3),(3,1),(4,1),(4,2)):
    d=defaultdict(list)
    for name,profile,*s in rows:d[profile].append(s[i]-s[j])
    wins=sum(v>1e-9 for g in d.values() for v in g)
    loss=sum(v<-1e-9 for g in d.values() for v in g)
    print(arms[i],'minus',arms[j],ci(d),wins,loss,100-wins-loss)
