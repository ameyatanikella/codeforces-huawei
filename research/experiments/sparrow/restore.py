"""Repeat a range of interrupted timing jobs with matched controls.
Keep the original logs, expose the corrected table under a new name.
"""
import sys,shutil,csv,os,random
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
tag,source,first,last=sys.argv[1:]
rows=list(csv.reader(open(d/(source+'.csv'))));header=rows.pop(0)
replace={(t[0],t[1]) for t in rows[int(first):int(last)]}
affected={x for x,y in replace}
for t in rows:
 if t[0] in affected and t[1] in ('v36d','v38_original','v38_original:r','spinnaker','spinnaker:r','kestrel_min','hawk_min'):replace.add((t[0],t[1]))
assert set((r[0],r[1]) for r in rows)>=replace
assert not (d/(tag+'.csv')).exists()
code=(d/'bench.py').read_text().split('jobs=[(p,name)')[0]
sys.argv=['bench',tag,'@'+str(b/'broad'),'1','1.25','spinnaker']
ctx={'__file__':str(d/'bench.py')}
exec(compile(code,str(d/'bench.py'),'exec'),ctx)
(b/tag).mkdir(exist_ok=True)
jobs=sorted((b/'broad'/(c+'.in'),a)for c,a in replace)
random.Random(71829).shuffle(jobs)
for r in rows:
 if (r[0],r[1]) in replace:continue
 path=b/source/(r[0]+'_'+r[1]+'.out')
 if not (b/tag/path.name).exists():os.link(path,b/tag/path.name)
with ctx['ThreadPoolExecutor'](7)as pool:new=list(pool.map(ctx['run'],jobs))
assert all(1.16<t[3]<1.5 and t[2]>0 for t in new)
lookup={tuple(t[:2]):t for t in new}
with open(d/(tag+'.csv'),'x') as f:
 w=csv.writer(f);w.writerow(header);w.writerows([lookup.get(tuple(t[:2]),t)for t in rows])
print(tag,len(replace),'new timings,',len(rows),'matched')
