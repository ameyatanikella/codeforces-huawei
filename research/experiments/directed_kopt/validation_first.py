from matched import compare
from common import *
from sixpace import use_recent
from balanced_clock import test
from direct import local
def deployment(tag,num,extra,seed):
 use_recent()
 arms=['pathlk'+str(i)for i in (47,65,*extra) if(g/('pathlk'+str(i))).exists()]
 donors=[q for q in ['donor100251','donor102264'] if(g/q).exists()]
 test(tag,'balance'+str(num),0,['judge403035776','pathlk47~','pathlk65~']+arms+donors,3.6,seed)
 compare(arms+donors,[tag]);local(arms+donors,[tag])
if __name__=='__main__':
 if not (g/'donor100251').exists():compile_all('donor100251')
 assert any((g/('pathlk'+str(i))).exists()for i in range(84,87))
 deployment('lkdeployed_i',62,[64,70,78,80,83,84,85,86],46597855)
