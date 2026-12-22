from pathlib import Path
import sys
name=sys.argv[1]
def get(n):return Path('research/sources/former_names/solver_'+n+'.cpp').read_text()
s=get('riverx' if name!='drifterx' else 'streamx')
if name!='deltax':
 t=get('triadx')
 a='   // Also close'
 b='    if(k==a||k==b)continue;'
 s=s[:s.index('   for(int side=0;side<2;side++){\n    int k=side?k1:k0;')]+t[t.index(a):t.index(b,t.index(a))]+s[s.index(b):]
if name in ('deltax','drifterx'):
 t=get('loomx')
 a='// Withdraw scattered'
 b='struct Drift'
 s=s[:s.index('// Take a candidate arc')]+t[t.index(a):t.index(b)]+s[s.index(b):]
 a='   if(soft&&frac>.45&&!(iters'
 b='   if(soft&&dual.mode'
 s=s[:s.index('   if(soft&&frac>=archStart')]+t[t.index(a):t.index(b,t.index(a))]+s[s.index(b):]
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
s=s.replace('#if defined(_WIN32) || defined(MOCK_WIN)\n','')
s=s[:s.index('#else\n#include <sys/resource.h>')]+s[s.index('static double elapsed()'):]
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
