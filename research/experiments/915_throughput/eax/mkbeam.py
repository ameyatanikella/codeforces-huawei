s=open('gtest2.cpp').read()
k='double cost=instr()-b0;'
a=s.index(k)
body=open('beam_body.txt').read()
s=s[:a]+body
s=s.replace('QQ+=llround(q*1000);','QQ+=llround(q*1000);extra+=(double)po*o;').replace('static double INV_B;','static double INV_B,extra=0;')
open('beam1.cpp','w').write(s)
