from matched import compare
from common import *
from balanced_clock import test
from sixpace import use_recent
def main():
 tag='lkcross_a'
 modes={'lklookahead':[17,2057], 'lkactive':[32,16384], 'lktorque':[8192], 'lkpivotal':[20,4113], 'lkgate':[8,32776], 'lkheatstrip':[128,4098], 'lkcyclefix':[10,1056]}
 rel=['pathlk'+str(x)for x in [36,47,51,55,60,61,62,63,64,65] if(g/('pathlk'+str(x))).exists()]
 arms=[n+':'+str(v) for n,mm in modes.items() for v in mm]
 use_recent()
 test(tag,'balance43',0,['judge403035776']+rel+arms,3.6,721837)
 compare(rel+arms,[tag])
if __name__=='__main__':
 from sequential import run
 run('screen_fifth validate_circuit sixth_bundle')
 main()
