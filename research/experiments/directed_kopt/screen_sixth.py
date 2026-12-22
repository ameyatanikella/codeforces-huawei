from matched import compare
from common import *
from balanced_clock import test
from sixpace import use_recent
def main():
 tag='lkdeployed_d'
 rel=['pathlk'+str(x)for x in [36,47,51,55,61,63,64,65,66,67,68] if(g/('pathlk'+str(x))).exists()]
 assert len(rel)>=8
 use_recent()
 test(tag,'balance46',0,['judge403035776']+rel,3.6,359344)
 compare(rel,[tag])
if __name__=='__main__':
 from sequential import run
 run('mosaic_math:mosaic_retest validate_closure phasecost')
 main()
 run('eighth_bundle eighth_screen')
