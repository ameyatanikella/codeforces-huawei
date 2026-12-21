"""Run the v36d oracle with the new candidate's proposal tables and merge offsets."""
import sys,subprocess
from pathlib import Path
base=Path('bin/v46_study').resolve()
src=Path(sys.argv[1]).resolve()
s=Path('research/experiments/v36/audit36.cpp').read_text()
if 'int offset=0' in src.read_text():
    s=s.replace('put(a.p);','''int skip=z%43;
  for(int i=0;i<skip;++i)for(int j=0;j<N;++j)net.p[net.n+i][j]=N-1-j;
  net.n+=skip;
  put(a.p);''').replace('net.solve(b,1.e6);','net.solve(b,1.e6,skip);')
    s=s.replace('inspectSmall();inspectLarge();','''inspectSmall();inspectLarge();
 // Legal replacement after a charged trajectory with a nonzero old total.
 auto a=generateCase(24,2,false);
 WindowPenalty w;
 for(int i=0;i<N;i++)w.multiplier[i]=4;
 w.init(a);w.total=8;fill(w.prefix+1,w.prefix+N+1,8);
 w.total=0;w.init(a);assertState(a,w);
 assert(w.total==0 && w.before(Move{})==0);''')
if 'credit46' in src.read_text():
    s=s.replace('net.n=0;bool prefixOK','fill_n(net.slots46,505,0);net.n=0;bool prefixOK').replace('   put(p);', '''   if(j<4)put(p);
   else{
    State q;q.init(p);
    Move m;m.a=randomBits.range(N-1);m.c=m.a+1+randomBits.range(N-1-m.a);
    net.credit46=1;prevDepth=7;
    net.record(q,m,7);assert(net.credit46==1);
    net.record(q,m,4);assert(net.credit46==0);
    int h=0;
    for(int i=0;i<m.c;++i){h|=1<<p[i];if(i>=m.a)prefixOK[h]=true;}
   }''').replace('inspectSmall();inspectLarge();','inspectSmall();fill_n(net.slots46,505,0);inspectLarge();')
(base/'audit.cpp').write_text(s)
subprocess.run(['g++','-O1','-std=c++23','-DPACKED_FIELDS','-DTESTING36',f'-DSOLVER="{src}"',
                '-fsanitize=address,undefined','-fno-sanitize-recover=all',base/'audit.cpp','-o',base/'audit'],check=True)
subprocess.run([base/'audit'],check=True)
