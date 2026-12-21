from pathlib import Path
import os,statistics as st
d=Path(os.environ['D'],'memo2')
for tag in ['LIFE=0','CHECK=1:LIFE=1','LIFE=20:MUL=0','LIFE=35:NARROW=0:MUL=0']:
 z=[list(map(int,p.read_text().split()))for p in sorted(d.glob('*memo:'+tag+'.err'))]
 z=[x for x in z if x[1]]
 print(tag,len(z),*[sum(v) for v in zip(*z)])
