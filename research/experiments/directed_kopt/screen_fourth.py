from common import *
from matched import compare
from balanced_clock import test
from sixpace import use_recent
def run():
 rel=['pathlk'+str(x) for x in [57,58,59]if(g/('pathlk'+str(x))).exists()]
 assert rel
 other=['pathlk'+str(x)for x in [26,36,47,51,52,53,54,55,56]]
 use_recent()
 tag='lkdeployed_b'
 test(tag,'balance42',0,['judge403035776']+rel+other,3.6,851999)
 compare(rel+other,[tag])
if __name__=='__main__':run()
