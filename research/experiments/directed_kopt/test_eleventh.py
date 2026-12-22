from matched import compare
from common import *
from sixpace import use_recent
from balanced_clock import test
from direct import local
if __name__=='__main__':
 use_recent()
 tag='lkdeployed_h'
 if not (g/"donor95957").exists():compile_all("donor95957")
 arms=['pathlk'+str(i)for i in (47,55,64,65,70,76,78,79,80,81,82,83) if(g/('pathlk'+str(i))).exists()]+['donor95957']
 test(tag,'balance57',0,['judge403035776','pathlk47~','pathlk65~']+arms,3.6,40839649)
 compare(arms,[tag]);local(arms,[tag])
