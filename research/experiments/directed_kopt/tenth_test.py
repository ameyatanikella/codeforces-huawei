from matched import compare
from common import *
from sixpace import use_recent
from balanced_clock import test
from direct import local
if __name__=='__main__':
 use_recent()
 tag='lkdeployed_g'
 arms=['pathlk'+str(i)for i in (36,47,55,61,64,65,70,72,73,74,75,76,77) if(g/('pathlk'+str(i))).exists()]
 assert len(arms)>=11
 test(tag,'balance54',0,['judge403035776','pathlk47~','pathlk65~']+arms,3.6,939124)
 compare(arms,[tag]);local(arms,[tag])
