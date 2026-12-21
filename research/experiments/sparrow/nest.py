from build import *
code=(d/'nest.inc').read_text()
(b/'nest.cpp').write_text(probe(s,code,'static Nest neq;neq.run(cur,rng,elapsed()+TL);'))
