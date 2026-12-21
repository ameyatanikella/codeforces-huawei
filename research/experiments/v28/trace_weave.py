from pathlib import Path
import re
s=Path('release_weave.cpp').read_text()
dp=int(re.search(r'layers=(\d+);',s)[1])
Path('depth.inc').write_text('constexpr int testDepth='+str(dp)+';\n')
q=s.index(' weightR=')
p=s.index(' double fraction=0;',q)
cfg=s[q:p]
cfg=cfg[:cfg.index(' const double lose=')]+''' invK=stepK;
 '''+'\n prevDepth=layers;\n'
cfg=cfg.replace('s.invQG','a.invQG')
cfg=re.sub(r'^ *const .*?;\n','',cfg,flags=re.M)
Path('configure.inc').write_text(cfg)
needle='int depth){\n int old=w.before(m);'
assert s.count(needle)==1
s=s.replace(needle,'''int depth){
 assert(depth>=0&&depth<=testDepth);
 ++attemptedLevel[testDepth-depth];
 int old=w.before(m);''')
needle='applyMove(s,h);w.update(s,h,p);return true;'
assert s.count(needle)==1
s=s.replace(needle,'++acceptedLevel[testDepth-depth];'+needle)
Path('instrumented_b.inc').write_text(s)
