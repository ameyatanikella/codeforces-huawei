from pathlib import Path
fcols='one two four eight internal small binary end weak either active1 active2 active3 active4 miss'
exec(Path('mentorrun.py').read_text().replace("trials recovered'", "trials recovered "+fcols+"'").split("def view(",1)[0])
for tag,subset in rows.items():
 print(tag,'draws cover, representable, 1 2 4 8, internal small binary, end weak either, 1 2 3 4 partial, mean count')
 for tiny in [False,True]:
  g=[r for r in subset if not tiny or r['freq']<=2]
  def measure(q):
   return sum(r[q]*r['gain'] for r in g)
  v=measure('region')
  print(len(g),*[round(measure(k)/(v if k not in ['region'] else measure('draws')),4) for k in ('region possible '+fcols).split()])
