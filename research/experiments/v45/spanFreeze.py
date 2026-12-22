from span import *
import difflib
params=dict(RATE=4,MODE=1,CAP=8)
s=make(base(),params)
s=s.replace('if(spanMode==0||len>1)','if(len>1)').replace(',spanMode=1;',';')
s=sub(s,'Routing v38.','Routing v45b.')
release('span8',s)
(d/'span8.diff').write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='research/sources/former_names/solver_v38_original.cpp',tofile='span8_readable.cpp')))
