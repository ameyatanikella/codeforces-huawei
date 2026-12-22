from seventh_bundle import *
from samepolicy import same
from prospective import check_timing
panel='lkcross_a'
i=int(sys.argv[1])
mod,t=options[i]
check_timing([panel])
same('pathlk'+str(i),mod.n,t,panel,mod.design(mode=t),mod.design())
