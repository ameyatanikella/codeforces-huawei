from common import *
from matched import compare
from balanced_clock import test
from sixpace import use_recent
tag='lkdeployed_e'
rels=['pathlk'+str(i)for i in [36,47,51,55,61,64,65,66,67,68,69,70,71] if(g/('pathlk'+str(i))).exists()]
if __name__=='__main__':
 assert 'pathlk69'in rels or 'pathlk70'in rels
 use_recent();test(tag,'balance48',0,['judge403035776']+rels,3.6,3725211)
 compare(rels,[tag])
 from sequential import run
 run('closuremove')
