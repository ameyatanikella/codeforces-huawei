from build import *
from focus import focus as cycles
from dualend import close2
from gapval import gapval
from resolve import m7,m9
def combine(z,branch,mode=0):
 if branch&1:
  z=close2(z)
  z=z.replace('atoi(envs("TRIAL","0"))','0')
 if branch&2:z=m7(gapval(z,35))
 if branch&4:z=m9(cycles(z,9))
 if branch&8:
  from sprout import sprout
  z=sprout(z,mode)
 if branch&16:
  from pulse import pulse
  z=pulse(z,71)
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
def suitable(v):
 from cpu import cpumany
 from crossing import audit
 forms={f'combo{a}':combine(kagu(),a)for a in v}
 cpumany(forms)
 many({'ctAud':audit(replace(forms['combo7'],'struct Filter{','static int debt=0;\nstruct Filter{'))})
if __name__=='__main__':
 choices=[3,5,6,7]
 if len(sys.argv)>1:suitable(choices)
 else:print([len(combine(kagu(),i))for i in choices])
