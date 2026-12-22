import sys
t=open('fb5c_body.txt').read()
s=open('gtest2.cpp').read().replace('#include "guide2.h"\nstatic Guide G;','#include "%s"\n#include "%s"'%(sys.argv[2] if len(sys.argv)>2 else 'guide5.h',sys.argv[3] if len(sys.argv)>3 else 'beam5.h'))
a=s.index(' int R=opt("R",6)')
s=s[:a]+' '+t
s=s.replace('QQ+=llround(q*1000);','QQ+=llround(q*1000);extra+=(double)po*o;').replace('static double INV_B;','static double INV_B,extra=0;')
open(sys.argv[1]+'.cpp','w').write(s)
