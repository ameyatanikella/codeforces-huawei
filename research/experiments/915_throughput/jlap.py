#!/usr/bin/env python3
"""jlap.py SRC OUT : lap timers between the stages of a repair step (SRC made by mkfast.py)"""
import sys
s=open(sys.argv[1]).read()
def r(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
r('#if defined(_WIN32) || defined(MOCK_WIN)\n#ifdef _WIN32','#if defined(__x86_64__)\n#define TICK __builtin_ia32_rdtsc()\n#else\n#define TICK 0ull\n#endif\n#if defined(_WIN32) || defined(MOCK_WIN)\n#ifdef _WIN32')
r('static bool chainStep(','static unsigned long long TS[24],LT;\nstatic inline void lap(int k){unsigned long long q=TICK;TS[k]+=q-LT;LT=q;}\nstatic bool chainStep(')
r(' if(depth==prevDepth)retried=false,extraSteps=8;',' lap(0);if(depth==prevDepth)retried=false,extraSteps=8;')
r('room<=cell.room+.024*scal)return false;\n','room<=cell.room+.024*scal){lap(1);return false;}\n lap(1);\n')
r(' if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;\n',' lap(2);if(v==w.forbidden)return false;\n turn(s,w,m,v);room-=v*pressure;\n lap(3);\n')
r('  Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);\n','  lap(4);Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);lap(5);\n')
r('  tc=reply.entries(s,g,options,tc);\n','  tc=reply.entries(s,g,options,tc);lap(6);\n')
r('  for(int t=0;t<ns;t++){{\n','  lap(7);\n  for(int t=0;t<ns;t++){{\n')
r('   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});','   lap(8);int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});lap(9);')
r('   if(ix<=prevDepth)continue;\n','   lap(10);if(ix<=prevDepth)continue;\n')
r('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;','    lap(8);if(gain<=(branch?second:best))continue;bool ok=precedenceBlock(s,h);lap(11);if(!ok)continue;')
r('  if(more.b){\n','  lap(8);if(more.b){\n')
r(' turn(s,w,inv,-v);cell=',' lap(12);turn(s,w,inv,-v);lap(3);cell=')
r('  if((iters&255)==0){\n   double t=elapsed();','  if((iters&255)==0){if(!iters)LT=TICK;\n   double t=elapsed();')
s=s.replace('purse.reset();closeWindows();\n offerBest(s);\n BADN=0;','purse.reset();closeWindows();\n offerBest(s);\n BADN=0;\n {puts("outside memo delta1 turn inspect chron reply list judge windows exact prec rest");for(int i=0;i<13;i++)printf("%.0f ",TS[i]/1e6);puts("Mcyc");}')
open(sys.argv[2],'w').write(s)
