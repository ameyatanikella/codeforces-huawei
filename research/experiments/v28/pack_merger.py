from pathlib import Path
from shrink import compact
import re,collections
exec(open("base.py").read())
s=Path("release.cpp").read_text()
pre("static State stash[64];",Path('weave.inc').read_text())
rep('    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2)\n     splice(cur,stash[(ns-1-j)%64],TL*f,153,1.);','''    for(int j=0;j<min(ns,64)&&elapsed()<TL*f;j+=2){
     const auto &D=stash[(ns-1-j)%64];
     weave(cur,D,9,TL*f);
     splice(cur,D,TL*f,153,1.);
    }''')
rep('Routing v28.','Routing v28b.')
put('release_weave.cpp')
exec(('# Macro aliases'+Path('pack.py').read_text().split('# Macro aliases',1)[1]).replace("Path('compact.cpp')","Path('compact_weave.cpp')"))
