"""Promote only after verifying both directions of the compound exchange."""
from matched import compare as show_paired
import duplex
from marchrelease import deepMove
from splitfreeze import freeze
from verifyfan import withfan
from extensions import *
from balanced_clock import test
def addMarch(z):
 src=deepMove(32)
 a='   if(!m.type){turn(s,win,m,diff);}'
 b=section(src,'   if(!m.type){\n    // Keep the accepted proposal','\n   else{applyMove(s,m);win.update(s,m,diff);}')
 assert z.count(a)==1
 return z.replace(a,b)
def moves():
 early=freeze(1040,extra=True)
 assert early==(root/'research/sources/former_names/solver_pathlk34.cpp').read_text()
 return {'pathlk42':addMarch(early),'pathlk43':withfan(early),'pathlk44':duplex.prototype(mode=2)}
def issue():
 assert '182 valid' in (j/'duplexproof.log').read_text()
 codes=moves()
 if not all((g/q).exists()for q in codes):publish(codes,goal=66290)
 for n,z in codes.items():assert (root/'research/sources/former_names'/('solver_'+n+'.cpp')).read_text()==z
 return list(codes)
def probe():
 names=issue()
 n='lkduplex';tag='lkgather_a'
 names+=[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]
 arms=names+[n+':'+str(i)for i in [0,1,2,6,8,10,14,16,18,34,66,128,130,258,512,1026,2050]]
 test(tag,'balance13',1,arms+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk36','pathlk39'],3.6,396711)
 duplex.stats(tag);report([tag]);show_paired(names+['pathlk26','pathlk34','pathlk36'],[tag])
if __name__=='__main__':
 from sequential import run
 run('validate_compound joins_release validation_one validate_quench newround')
 probe()
 run('conveyor billstudy replica')
