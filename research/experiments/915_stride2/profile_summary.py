from pathlib import Path
from statistics import median
d=Path(__file__).parent
a=[dict(zip(t[::2],map(int,t[1::2]))) for t in (l.split() for l in (d/'root.log').read_text().splitlines())]
print(len(a))
print('root sampled duration / budget',median(x['ns']*x['root']/x['timed']/1.1e9 for x in a if x['timed']))
print('median calls per root',median(x['calls']/x['root'] for x in a if x['root']))
for key in ['root','calls','entered','proposed','win','pass','closes']:
 print(key,sum(x[key] for x in a))
