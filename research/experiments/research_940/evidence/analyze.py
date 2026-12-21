from pathlib import Path
import csv,sys,json,statistics,collections
w=Path('/tmp/routing_direction_940');name=sys.argv[1];rows=list(csv.DictReader((w/name).open()));index=collections.defaultdict(dict)
for r in rows:index[(r['config'],r['input_seed'],r['rng'])][r['arm']]=float(r['points'])
res={}
for arm in sorted({r['arm'] for r in rows}-{'base'}):
 p=[(key,x[arm],x['base']) for key,x in index.items() if arm in x and 'base'in x];d=[a-b for k,a,b in p];base=sum(b for k,a,b in p)
 res[arm]={'pairs':len(p),'base_total':base,'total':sum(a for k,a,b in p),'delta':sum(d),'percent':100*sum(d)/base,'wins':sum(x>1e-8 for x in d),'losses':sum(x< -1e-8 for x in d),'mean_delta_se':statistics.stdev(d)/len(d)**.5,'by_family':{k:sum(a-b for key,a,b in p if key[0]==k) for k in sorted(set(key[0]for key,a,b in p))}}
print(json.dumps(res,indent=2));(w/(Path(name).stem+'_summary.json')).write_text(json.dumps(res,indent=2))
