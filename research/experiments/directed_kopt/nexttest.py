from matched import compare
from common import *
from sixpace import use_recent
from balanced_clock import test
from direct import local
if __name__=='__main__':
 use_recent()
 tag='lkdeployed_f'
 arms=['pathlk'+str(i)for i in (36,47,55,61,64,65,68,70,72,73,74)if(g/('pathlk'+str(i))).exists()]
 assert len(arms)>=9
 test(tag,'balance52',0,['judge403035776']+arms,3.6,483381)
 compare(arms,[tag]);local(arms,[tag])
 from sequential import run
 run('fresh_profiles circuitrace')
