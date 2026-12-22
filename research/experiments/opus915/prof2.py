# breakdown of everything outside chainStep. buckets: 0 rest 1 chain 2 arch 3 circuit 4 dual 5 net/merge 6 periodic 7 proposals 8 offerBest 9 mirror+relief
import sys,subprocess as sp
from pathlib import Path
src,out,tick=sys.argv[1:4]
sp.run(['python3','-I','fixed.py',src,out+'.cpp',tick,'judge'],check=True)
s=Path(out+'.cpp').read_text()
def R(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a[:80]);s=s.replace(a,b)
R('struct RNG{','static unsigned long long CT[10],T0_;\n#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}\nstruct RNG{')
R('purse.fresh();\n relief.init();','T0_=__builtin_ia32_rdtsc();purse.fresh();\n relief.init();')
R('   if(soft&&frac>=reflect&&','   TK(0)if(soft&&frac>=reflect&&')
R('   if(soft&&circuit.plan&&','   TK(9)if(soft&&circuit.plan&&')
R('   if(soft&&frac>=archStart','   TK(3)if(soft&&frac>=archStart')
R('   if(soft&&dual.mode&&','   TK(2)if(soft&&dual.mode&&')
R('   if(mainPass&&shortlist&&frac>=.08+memory0','   TK(4)if(mainPass&&shortlist&&frac>=.08+memory0')
R('   if(N>=20&&(iters&16383)==0){','   TK(5)if(N>=20&&(iters&16383)==0){')
R('  \n  extension=recovery/invT;\n','  if(!(iters&255))TK(6)\n  extension=recovery/invT;\n')
R('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     TK(7)bool ok_=chainStep(s,win,m,d+coin,price,pressure,prevDepth);TK(1)if(ok_){')
R('     done=chainStep(s,win,m,pressure*diff,price,pressure,prevDepth);','     TK(7)done=chainStep(s,win,m,pressure*diff,price,pressure,prevDepth);TK(1)')
R(' if(!win.total&&(d>0||soft||price!=1.0)&&s.cost<=B)offerBest(s);\n',' TK(7)if(!win.total&&(d>0||soft||price!=1.0)&&s.cost<=B)offerBest(s);TK(8)\n')
R(' unsigned hs=0;',' TK(0)for(int i=0;i<10;i++)printf("%.0f ",CT[i]*1e-6);unsigned hs=0;')
Path(out+'.cpp').write_text(s)
