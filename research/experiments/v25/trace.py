from pathlib import Path
s=Path('release.cpp').read_text()
needle='int depth){\n int old=w.before(m);'
assert s.count(needle)==1
s=s.replace(needle,'''int depth){
 assert(depth>=0&&depth<=5);
 ++attemptedLevel[5-depth];
 int old=w.before(m);''')
needle='if(gain>0){applyMove(s,h);'
assert s.count(needle)==1
s=s.replace(needle,'if(gain>0){++acceptedLevel[5-depth];applyMove(s,h);')
Path('instrumented.inc').write_text(s)

import re
configs=re.findall(r'(?:nextK|invK|stepK)=(?:[0-9]+|stepK);',s)
assert len(configs)==3
Path('configure.inc').write_text('\n'.join(configs)+'\n')
