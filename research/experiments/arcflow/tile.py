from pathlib import Path
d=Path('research/experiments/arcflow')
s=(d/'probe.py').read_text().replace('ThreadDP','Tiling').replace('thread.inc','tile.inc').replace('probe.cpp','tile.cpp').replace('while(elapsed()<stop)','while(elapsed()<stop&&tries<3)').replace('wins+=w.run(cur,rng,tries%5);tries++;','int n=w.run(cur,stop,5);wins+=n;tries++;if(!n)break;').replace('w.tests,w.valid','w.checked,(long long)((elapsed()-stop+TL)*1000)')
exec(s)
