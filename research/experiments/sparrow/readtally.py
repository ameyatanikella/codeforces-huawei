from pathlib import Path
import collections,sys,statistics,csv
d=Path('bin/sparrow')/sys.argv[1]
names='quick fan propose heatBath chainStep turn arch lift mirror rerank pairCuts coalitions incoming prices cand anneal polish exactDP prec win trellis rescue rerankBoth allSA'.split()
m=collections.defaultdict(list)
for p in d.glob('*.log'):
 if len(sys.argv)>2 and int(p.stem[1:3])not in list(map(int,sys.argv[2:])):continue
 for a in csv.reader(p.open()):
  if len(a)==5:
   k,c,d0,ns,h=map(float,a)
   m[int(k)].append((c*1e-3,c*ns*1e-9,ns,h))
for i,t in sorted(m.items()):
 print('%10s %8.2fk %6.3f %6.1fns %7.0f'%(names[i],*map(statistics.mean,zip(*t))))
