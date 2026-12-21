from common import *
import difflib
sys.path.insert(1,str(d.parent/'v46'))
from market_build import market
from batch import batch
from candidate import scarce
def make(choice):
 s=batch(base())
 if choice=='combined':s=scarce(s)
 if choice in ('combined','light'):s=market(s,'.3','1.')
 elif choice=='priced':s=market(s)
 else:raise ValueError(choice)
 s=s.replace('Routing v38.','Routing v47.')
 (d/'release.diff').write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v47.cpp')))
 release('release',s,extra='slots46 credit46 cap46 log46 window46 block46 parts46 depth46 level46 span46 lanes zeros'.split())
 write('trace',counts(s))
if __name__=='__main__':make(sys.argv[1])
