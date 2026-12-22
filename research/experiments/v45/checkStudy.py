"""Integrity checks for the files referenced by the v45 scorecard."""
from pathlib import Path
import sys,csv,re,collections,json
root=Path(__file__).resolve().parents[3]
d=Path(__file__).resolve().parent
r=root/'research/results/v45'
def pairs(a,b):
 assert a.read_bytes()==b.read_bytes(),(a,b)
def main(tags):
 b=root/'bin/v45_study'
 pairs(root/'versions/compact/v45.cpp',b/'release.cpp')
 pairs(root/'research/sources/former_names/solver_v45.cpp',b/'release_readable.cpp')
 pairs(d/'relative_to_original.diff',b/'release.diff')
 pairs(root/'versions/compact/v45.cpp',b/'gnu/src/release.cpp')
 data=(b/'release.cpp').read_bytes()
 assert b'\r' not in data
 assert len(data)+data.count(b'\n')<=65536
 print('v45 CRLF bytes',len(data)+data.count(b'\n'))
 for p in [r.parent/'v45_analysis.md',d/'README.md']:
  refs=re.findall(r'\]\(([^)]+)\)',p.read_text())
  for path in refs:
   if not path.startswith('https://'):assert (p.parent/path).is_file(),path
  print(p.name,len(refs),'references, local targets present')
 include=['support','steering','paths','fresh','shadow','stress','runs',*tags]
 counters=collections.Counter();n=0;workers=[];loads=[]
 for tag in include:
  workers.append(json.loads((b/tag/"manifest.json").read_text())["w"])
  rows=list(csv.DictReader((r/(tag+'.csv')).open()))
  counters.update(row['status'] for row in rows)
  n+=len(rows)
  assert all(int(x['rss'])<256*1024*1024 for x in rows)
  loads.extend([tuple(map(float,x.split())) for x in (r/(tag+'.load')).read_text().splitlines()])
 assert max(workers)<=4
 print('timed outputs',n,dict(counters),'max workers',max(workers),'peak background CPU in cores',max(x[1]for x in loads)/100,'minimum free memory %',min(x[2]for x in loads))
 assert counters['OK']==n
 records=list(csv.DictReader((r.parent/'official_results.csv').open()))
 scores=[x for x in records if x['version']=='v45_g23']
 assert len(scores)==25
 t='\n'.join(' '.join([x['time_ms'],x['mem_mb'],x['points']])for x in scores)
 n=0
 for c in t:n=(31*n+ord(c))&4294967295
 assert (len(t),n)==(549,3069723157)
 assert sum(int(x['points'].replace('.',''))for x in scores)==9126683474783
 print('All 25 rows match browser checksums.')
if __name__=='__main__':main(sys.argv[1:])
