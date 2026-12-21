from build import *
(b/'partition.cpp').write_text(probe(s,(d/'partition.inc').read_text(),'static SplitJoin q0;q0.run(cur,rng,elapsed()+TL);'))
