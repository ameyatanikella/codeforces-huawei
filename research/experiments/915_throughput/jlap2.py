#!/usr/bin/env python3
"""jlap2.py SRC OUT : lap timers for the vector version, inside and outside the repair step"""
import sys
s=open(sys.argv[1]).read()
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
r('typedef int VI ','#if defined(__x86_64__)\n#define TICK __builtin_ia32_rdtsc()\n#else\n#define TICK 0ull\n#endif\ntypedef int VI ')
r('struct Z32{','static unsigned long long TS[32],LT;\nstatic inline void lap(int k){unsigned long long q=TICK;TS[k]+=q-LT;LT=q;}\nstruct Z32{')
r(' if(depth==prevDepth)retried=false,extraSteps=8;',' lap(0);if(depth==prevDepth)retried=false,extraSteps=8;')
r('room<=cell.room+.024*scal)return false;\n','room<=cell.room+.024*scal){lap(1);return false;}\n lap(1);\n')
r(' if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;\n',' lap(2);if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;\n lap(3);\n')
r('  Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);\n','  lap(4);Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);lap(5);\n')
r('  tc=reply.entries(s,g,options,tc);\n','  tc=reply.entries(s,g,options,tc);lap(6);\n')
r('  for(int t=0;t<ns;t+=8){\n   const VI I=','  lap(7);\n  for(int t=0;t<ns;t+=8){\n   const VI I=')
r('   for(unsigned f=lanes(ok);f;f&=f-1){\n','   lap(13);for(unsigned f=lanes(ok);f;f&=f-1){\n')
r('   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});','   lap(8);int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});lap(9);')
r('   if(ix<=prevDepth)continue;\n','   lap(10);if(ix<=prevDepth)continue;\n')
r('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;','    lap(8);if(gain<=(branch?second:best))continue;bool ok=precedenceBlock(s,h);lap(11);if(!ok)continue;')
r('  if(more.b){\n','  lap(8);if(more.b){\n')
r(' turn(s,w,inv,-v);cell=',' lap(12);turn(s,w,inv,-v);lap(3);cell=')
# outside
r('  if((iters&255)==0){\n   double t=elapsed();','  lap(14);if((iters&255)==0){if(!iters)LT=TICK;\n   double t=elapsed();')
r('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n  }\n','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n   lap(15);\n  }\n')
r('  double d=deltaF(s,m,1,price);\n  if(soft){','  lap(16);double d=deltaF(s,m,1,price);\n  if(soft){')
r('    if(filter0.select(','    lap(17);if(filter0.select(')
r('     prevDepth=fraction>=origin?layers:0;\n','     lap(18);prevDepth=fraction>=origin?layers:0;\n')
s=s.replace('purse.reset();closeWindows();\n offerBest(s);\n BADN=0;','purse.reset();closeWindows();\n offerBest(s);\n BADN=0;\n {puts("pre memo delta1 turn inspect chron reply list exactself windows exact prec rest screen | loopend per256 proposed judge256 select");for(int i=0;i<19;i++)printf("%.0f ",TS[i]/1e6);puts("Mcyc");}')
open(sys.argv[2],'w').write(s)
