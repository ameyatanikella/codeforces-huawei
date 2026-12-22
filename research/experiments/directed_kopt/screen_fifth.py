from matched import compare
from common import *
from balanced_clock import test
from sixpace import use_recent
def main():
 tag='lkdeployed_c'
 rel=['pathlk'+str(x)for x in [36,47,60,61,62] if(g/('pathlk'+str(x))).exists()]
 assert len(rel)>=4
 use_recent()
 test(tag,'balance23',1,['judge403035776']+rel,3.6,944721)
 compare(rel,[tag])
if __name__=='__main__':main()
