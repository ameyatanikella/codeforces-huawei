# prof.py SRC OUT TICK : judge-flavour fixed build with cycle counters
import sys,subprocess as sp
from pathlib import Path
src,out,tick=sys.argv[1:4]
sp.run(['python3','-I','fixed.py',src,out+'.cpp',tick,'judge'],check=True)
s=Path(out+'.cpp').read_text()
def R(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a[:80]);s=s.replace(a,b)
R('struct RNG{','static unsigned long long CT[8],T0_;\n#define TK(i) {auto q_=__builtin_ia32_rdtsc();CT[i]+=q_-T0_;T0_=q_;}\nstruct RNG{')
# 0 anneal/other 1 turn 2 generate 3 screen 4 survivors 5 window charge
R(' if(depth==prevDepth)retried=false,extraSteps=8;',' TK(depth==prevDepth?0:4)if(depth==prevDepth)retried=false,extraSteps=8;')
R(' turn(s,w,m,v);room-=v*pressure;',' TK(6)turn(s,w,m,v);room-=v*pressure;TK(1)')
s=s.replace('  for(int t=ns;t&7;t++)','  TK(2)for(int t=ns;t&7;t++)')
OLD='  for(int t=0;t<ns;t+=8){\n   for(unsigned f=pass' in s
if OLD:R('  for(int t=0;t<ns;t+=8){\n   for(unsigned f=pass','  TK(3)for(int t=0;t<ns;t+=8){\n   for(unsigned f=pass')
if not OLD:
 R('  for(int t=0;t<ns;t+=8)for(unsigned f=pass','  TK(3)for(int t=0;t<ns;t+=8)for(unsigned f=pass');R('  for(int left=branch?2:1;nl;){','  TK(5)for(int left=branch?2:1;nl;){')
else:R('   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});','   TK(4)int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});TK(5)')
R(' turn(s,w,inv,-v);',' TK(4)turn(s,w,inv,-v);TK(1)')
s=s.replace('reply.write(trial);turn(s,w,h,%s);return true;'%('p' if OLD else 'd'),'reply.write(trial);TK(4)turn(s,w,h,%s);TK(1)return true;'%('p' if OLD else 'd'))
s=s.replace('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','bool ok_=chainStep(s,win,m,d+coin,price,pressure,prevDepth);TK(4)if(ok_){')
R(' unsigned hs=0;',' TK(0)for(int i=0;i<7;i++)printf("%.0f ",CT[i]*1e-6);unsigned hs=0;')
R('purse.fresh();\n relief.init();','T0_=__builtin_ia32_rdtsc();purse.fresh();\n relief.init();')
Path(out+'.cpp').write_text(s)
