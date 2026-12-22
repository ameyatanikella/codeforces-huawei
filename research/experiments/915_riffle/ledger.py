from pathlib import Path
import csv,statistics as s,collections,random
r=collections.defaultdict(dict)
for x in csv.DictReader(open('research/results/official_results.csv')):
 try:r[x['version']][int(x['test'])]=float(x['points'])
 except (ValueError,KeyError):pass
r={k:list(map(v.get,range(1,26))) for k,v in r.items() if set(v)==set(range(1,26)) and min(v.values())>0}
def report(g):
 vals=list(map(sum,g))
 print(len(g),*[round(x,4) for x in (min(vals),s.mean(vals),s.stdev(vals),max(vals),sum(map(max,zip(*g))))])
report(list(r.values()))
group=[v for k,v in r.items() if k.startswith('memo915')]
report(group)
a=r['memo915crowd_g23']
for k in ['junctions','rethread','remap','bids','halo','stepover','sortedcost','ports','relight','credits','latearc','archfix']:
 if 'memo915'+k+'_g23' not in r:continue
 b=r['memo915'+k+'_g23'];diff=[u-v for u,v in zip(b,a)]
 print(k, sum(t>0 for t in diff),diff.count(0),round(sum(diff),4),round(sum(max(t,0) for t in diff),4))
