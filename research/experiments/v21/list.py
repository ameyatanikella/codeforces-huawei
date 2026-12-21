from pathlib import Path
import sys,random
rng=random.Random(374)
files=[]
for d in ('hard','fp','tf','dr'):
 ps=sorted(Path('../research_v20/improvement_holdout_inputs',d).glob('*.in'))
 rng.shuffle(ps)
 files+=ps[:int(sys.argv[1])]
ps=sorted(Path('../research_v20/bench_shadow').glob('*.in'))
files+=[p for p in ps if int(p.stem.split('N')[1])>250]
rng.shuffle(files)
print(' '.join(map(str,files)))
