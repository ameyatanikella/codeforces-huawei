"""Run the v36d oracle with the new candidate's proposal tables and merge offsets."""
import os,sys,subprocess
from pathlib import Path
base=Path('bin/v39_study').resolve()
src=Path(sys.argv[1]).resolve()
s=Path('research/experiments/v36/audit36.cpp').read_text()
if 'static void openings(' in src.read_text():
    s=s.replace('for(int j=0;j<1100;j++){','''closeScale=29000/(100./QG_EST+.002);
  for(int i=0;i<N;++i)for(int j=0;j<N;++j)
   merit[i][j]=int(closeScale*(sv(i,j)/QG_EST-.002*rv(i,j)));
  for(int j=0;j<1100;j++){
   if(!(j%7))openings(a);''')
if 'static void markJoin(' in src.read_text():
    s=s.replace('State base=a;', '''State base=a;
  trailCount=0;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)
    merit[i][j]=int((sv(i,j)/QG_EST-.002*rv(i,j))*29000/(100./QG_EST+.002));
  for(int j=0;j<256;j++){
   int x=randomBits.range(N-1);
   Move m;m.a=x;m.b=x+1;m.c=x+1;
   markJoin(a,m);
   int u=chooseTail(randomBits.next());
   assert(u>=0&&u<N);
  }''')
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
if 'WindowPenalty*win=nullptr' in src.read_text():
    extra=Path('research/experiments/v38_reconnect/soft_oracle.inc').read_text()
    s=s.replace('int main(){',extra+'\nint main(){').replace('inspectSmall();inspectLarge();','inspectSmall();inspectLarge();checkJoins();')
(base/'audit.cpp').write_text(s)
subprocess.run(['g++','-O1','-std=c++23','-DPACKED_FIELDS','-DTESTING36',f'-DSOLVER="{src}"',
                '-fsanitize=address,undefined','-fno-sanitize-recover=all',base/'audit.cpp','-o',base/'audit'],check=True)
subprocess.run([base/'audit'],check=True)
