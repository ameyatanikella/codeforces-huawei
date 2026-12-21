"""A second designed experiment centered on Vireo. Use paired opposite
policy perturbations and two fresh groups to measure replicability.
A specialized release never contains the experimental switches."""
from vireo import *
axes=[
 ('rate','.56*(.45+frac)','@*(.45+frac)','.38','.74'),
 ('slope', '.45+frac','.95+@(frac-.5)','0.*','1.55*'),
 ('filterStep','boundary+.0022*','boundary+@*','.00083','.0056'),
 ('origin','origin=.039;','origin=@;','.018','.082'),
 ('weight','weightR=.82;','weightR=@;','.67','.97'),
 ('loose','limitR=.34;','limitR=@;','.185','.495'),
 ('cap','pruneR=.7;','pruneR=@;','.47','.93'),
 ('extend','recovery=1.63;','recovery=@;','1.055','2.205'),
 ('earlyDepth','   layers=12;', '   layers=frac<.44?@:12;','6','15'),
 ('lateDepth',':12;\n   chance=',':@;\n   chance=','9','15'),
 ('cuts','nextK=30;','nextK=@;','20','40'),
 ('shortlist','stepK=5;','stepK=@;','4','6'),
 ('expiry','timeoutR=6;', 'timeoutR=@;','2','10'),
 ('aversion','caution=.6;', 'caution=@;','.24','.96'),
 ('lifetime','tide.at-cell.when<4800', 'tide.at-cell.when<@','840','26000'),
 ('memoExtra','room<=cell.room)', 'room<=cell.room+@*scal)','(-.045)','.045'),
 ('earlyFan','frac<.42?10:13;', 'frac<.42?@:13;','7','13'),
 ('lateFan',':13;\n   if(soft&&frac>=reflect',':@;\n   if(soft&&frac>=reflect','11','15'),
 # Each fan consumes one 64-bit word in 12-bit slices. A sixth coin
 # would receive only four random bits and inflate the acceptance rate.
 ('fanWidth','multiK=4;', 'multiK=@;','3','5'),
 ('coal','coalP=5;', 'coalP=@;','3','7'),
 ('old','   if(soft&&frac>=reflect','   oldP=@;\n   if(soft&&frac>=reflect','1','3'),
 ('memoryRamp',';\n   if(soft&&frac>=reflect', '+(frac<.45?-1:1)*@;\n   if(soft&&frac>=reflect','(-1)','1'),
 ('rebate','strength=.76;', 'strength=@;','.59','.93'),
 ('hurdle','loss[x]+.035*unit;', 'loss[x]+@*unit;','(-.025)','.095'),
 ('stopRelief','clamp(.958-frac', 'clamp(@-frac','.865','1.012'),
 ('taxStart','initprice=.35,', 'initprice=@,','.02','.68'),
 ('taxEnd','pEnd=0.747;', 'pEnd=@;','.53','.964'),
 ('target','factor=2.09,', 'factor=@,','1.62','2.56'),
 ('fade','fade=0.05;', 'fade=@;','.03','.08333'),
 ('pressure','CH=0.059,', 'CH=@,','.025','.14'),
 ('mirror','double reflect=.45;', 'double reflect=@;','.355','.545'),
 ('sample','const int freq=8;', 'const int freq=@;','4','12'),
]
names=[a[0]for a in axes]
def combine(z,fixed=None):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 for j,(nm,t,rep,lo,hi) in enumerate(axes):
  if nm=='slope':
   lo='0.';hi='1.55';rep=rep.replace('@(', '@*(')
  if fixed is not None:
   arg=fixed.get(nm)
   if arg is None:
    if nm=='earlyDepth':arg='12'
    elif nm=='earlyFan':arg='10'
    elif nm=='old':arg='2'
    else:continue
   v={'hi':hi,'lo':lo}.get(arg,str(arg))
  else:v='(testBit('+str(j)+')?'+hi+':'+lo+')'
  sub(t,rep.replace('@',v))
 if fixed is None:
  sub('static int N;', '''static unsigned gradientMask;
static inline bool testBit(int i){return (gradientMask>>i)&1u;}
static int N;''')
  sub(' propagateWindows();',''' propagateWindows();
 int rowNo=atoi(envs("MODE","0"));
 RNG design((B^(0x89a4e601bf035939ULL*(27+rowNo/2)))+rng.s);
 for(int warm=0;warm<15;warm++)design.next();
 gradientMask=unsigned(design.next()>>21)^(rowNo%2?-1u:0u);
 fprintf(stderr,"mask %u\\n",gradientMask);''')
  sub('purse.reset();closeWindows();','fprintf(stderr,"metric %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=combine(vireo())
 print('axes',len(names))
 assert all(z.count('testBit('+str(i)+')')==1 for i in range(32))
 assert 'testBit' not in combine(vireo(),{})
 (b/'gradient.cpp').write_text(z)
