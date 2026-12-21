"""Retest the two slow launches with all executables warmed. Preserve the first runs."""
from pathlib import Path
exec(Path('default_time.py').read_text().split("if __name__==")[0].replace("base/'orders'", "base/'repeat'"))
(base/'repeat').mkdir(exist_ok=True)
orig=list(csv.DictReader(open('language.csv')))
cases=sorted(set([r['file'] for r in orig if r['under_5s']=='0']+[paths[0].name,paths[1].name]))
batch=[(p,a)for p,a in jobs if p.name in cases]
for arm in arms:
 with open('../../tests/ex/ex1.in')as fi:
  assert subprocess.check_output([base/arm],stdin=fi,text=True,env=env).strip()=='2 1 3 4'
with cf.ThreadPoolExecutor(max_workers=4)as pool:
 rows=list(pool.map(run,batch))
with open('repeat.csv','w')as o:
 w=csv.writer(o);w.writerow(list(orig[0]));w.writerows(rows)
for z in rows:print(z[0],z[2],z[4],z[6],z[12],z[15])
assert all(r[5] and not r[11] for r in rows)
