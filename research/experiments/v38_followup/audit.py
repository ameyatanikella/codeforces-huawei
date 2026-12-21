"""Independent checks against recomputed penalties, including equality at the cutoff."""
from pathlib import Path
import subprocess,sys
d=Path('bin/v38_reconnect')
src=(d/(sys.argv[1]+'_readable.cpp')).resolve()
audit=Path('research/experiments/v36/audit36.cpp').read_text()
def inject(target,replacement):
    global audit
    assert audit.count(target)==1
    audit=audit.replace(target,replacement)
inject('put(a.p);','''int skip=z%43;
  for(int i=0;i<skip;++i)for(int j=0;j<N;++j)net.p[net.n+i][j]=N-1-j;
  net.n+=skip;
  put(a.p);''')
inject('net.solve(b,1.e6);','net.solve(b,1.e6,skip);')
inject('static void inspectMove(', 'static int checked=0,charged=0;\nstatic void inspectMove(')
inject(' probed[m.type]++;',''' if(!m.type){
  // The truth is calculated above from the fully rotated permutation.
  // Check a strict comparison, equality and both signs of partial charges.
  for(double pressure:{0.,.000001,.00038}){
   int delta=d==w.forbidden?0:d-w.total;
   for(int shift:{-1,0,1}){
    double bound=-.0002,room=(delta+shift)*pressure+bound;
    auto early=[&](int partial){return room<=pressure*partial+bound;};
    int value=w.delta(a,m,w.before(m),early);
    bool allowed=value!=w.forbidden&&!early(value);
    assert(allowed==(d!=w.forbidden&&!early(delta)));
    if(allowed)assert(value==delta);
    ++checked;charged+=w.total!=0;
   }
  }
 }
 probed[m.type]++;''')
inject('inspectSmall();inspectLarge();','''inspectSmall();inspectLarge();
 printf("Checked %d partial rejections including %d charged starting orders.\\n",checked,charged);''')
if 'static void incoming(' in src.read_text():
    inject('  for(int j=0;j<1100;j++){','''  for(int j=0;j<1100;j++){
   int v=j%N;
   incoming(a,v);
   assert(is_permutation(invQ[v],invQ[v]+nr[v],origQ[v]));''')
(d/'audit_after.cpp').write_text(audit)
subprocess.run(['g++','-O1','-std=c++23','-DPACKED_FIELDS','-DTESTING36',f'-DSOLVER="{src}"',
                '-fsanitize=address,undefined','-fno-sanitize-recover=all',d/'audit_after.cpp','-o',d/'audit_after'],check=True)
subprocess.run([d/'audit_after'],check=True)
