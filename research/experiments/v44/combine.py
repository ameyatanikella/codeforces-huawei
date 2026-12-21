from profile import b,base
from branch import counts
import local_heat,ripple
if __name__=='__main__':
 (b/'flux.cpp').write_text(local_heat.modify(ripple.change(counts(base()),dict(MODE=1,BACK=24,BEGIN=.38))))
