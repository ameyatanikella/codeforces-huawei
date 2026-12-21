from build import *
(b/'orbit.cpp').write_text(probe(s,(d/'orbit.inc').read_text(),'static Orbit ob;ob.run(cur,rng,elapsed()+TL);'))
