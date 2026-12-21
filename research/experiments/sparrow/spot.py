from build import *
s=s.replace('static bool retried;', 'static int winL=0,winH=505;static bool retried;').replace('if(L==m.a&&D-1==m.c','if(L<winL||D>winH)continue;\n    if(L==m.a&&D-1==m.c')
(b/'spot.cpp').write_text(probe(s,(d/'spot.inc').read_text(),'focus(cur,rng,elapsed()+TL);'))
