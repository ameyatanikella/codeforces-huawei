"""Matched fresh review of deployable builds against both controls and parent arms."""
from matched import compare
from common import *
from sixpace import use_recent
from balanced_clock import test
def panel():
 names=['pathlk'+str(x) for x in [26,36,47,49,51,52,53,54,55,56]if(g/('pathlk'+str(x))).exists()]
 tag='lkdeployed_a'
 use_recent()
 test(tag,'balance38',0,['judge403035776','lklikely:1']+names,3.6,273625)
 compare(names+['lklikely:1'],[tag])
if __name__=='__main__':panel()
