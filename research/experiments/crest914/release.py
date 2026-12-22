from pathlib import Path
import sys,subprocess as sp
name=sys.argv[1]
b=Path('bin/crest914')
if name=='soundings':
 s=(b/'deep.cpp').read_text().replace('static bool retried;','').replace('static int retries,scheme;', 'static int retries;').replace('scheme=atoi(envs("MODE","1"));','').replace('scheme==2?3:1','3').replace('(scheme==3?2.4:1.6)','1.6').replace('(scheme==3?.26:.14)','.14').replace('   if(scheme==4)jitterR=0;', '').replace('    if(scheme==3&&fraction>.55)grant+=.26*scal;', '')
else:s=(b/(name+'.cpp')).read_text()
assert 'envs("MODE"' not in s
a=Path('research/sources/former_names/solver_'+name+'.cpp')
c=Path('versions/compact/'+name+'.cpp')
a.write_text(s)
sp.run(['python3','research/experiments/tidepool/pack.py',a,c],check=True)
sp.run(['g++-16','-O3','-march=native','-std=c++23',c,'-o',b/name],check=True)
