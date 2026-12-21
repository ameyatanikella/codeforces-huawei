import csv,sys,statistics as st,collections
rows=list(csv.DictReader(open(sys.argv[1])))
d=collections.defaultdict(dict)
for r in rows: d[(r['config'],r['seed'],r['rng'])][r['arm']]=float(r['points']); assert r['valid']=='True',r
arms=sorted({r['arm'] for r in rows}-{'base'})
for a in arms:
  diffs=[v[a]-v['base'] for v in d.values() if a in v and 'base' in v]
  if len(diffs)<2: continue
  tot=sum(v['base'] for v in d.values() if a in v and 'base' in v)
  print(f"{a:8s} n={len(diffs)} sum={sum(diffs):+.3f} ({100*sum(diffs)/tot:+.3f}%) mean={st.mean(diffs):+.4f} se={st.stdev(diffs)/len(diffs)**.5:.4f} W/L={sum(x>1e-9 for x in diffs)}/{sum(x<-1e-9 for x in diffs)}")
  if len(sys.argv)>2:
    pc=collections.defaultdict(list)
    for k,v in d.items():
      if a in v: pc[k[0]].append(v[a]-v['base'])
    print('   ',' '.join(f"{c}:{sum(x):+.2f}" for c,x in pc.items()))
