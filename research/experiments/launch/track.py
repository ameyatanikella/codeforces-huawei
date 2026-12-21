import sys,statistics as st
from pathlib import Path
from collections import defaultdict
from csv import DictReader
tag=sys.argv[1];r=Path('bin/launch')/tag
keys=defaultdict(list)
for x in DictReader((r/'scores.csv').open()):
 logs=(r/(x['arm']+'_'+x['file']+'.log')).read_text().splitlines()
 group=[[float(v)for v in t.split()[2:]]for t in logs if t.startswith('track ')]
 if len(group)<10:continue
 seeds=[float(z)for t in logs if t.startswith('seed ')for z in t.split()[1:]]
 keys[x['arm']].append((group,float(x['points']),seeds))
for k,rows in sorted(keys.items()):
 m=lambda f:st.mean(f(x)for x in rows)
 print(k,len(rows),'seed',round(m(lambda x:x[2][0]),4),'time',round(m(lambda x:x[2][1]),4),'entered to final',round(m(lambda x:x[0][0][0]),4),round(m(lambda x:x[1]),4),'progress',*[round(m(lambda x:x[0][j][0]),3)for j in [1,3,6,9]],'retention',*[round(m(lambda x:x[0][j][2]),3)for j in [1,3,6,9]])
