"""Matched default-seed replay of the 95 most recent published entries."""
from workshop import *
import re,csv,json,hashlib
first,last=23,117
anchors=('dunlin','kagu')
names=[r.split()[1]for r in (d/'runs.tsv').read_text().splitlines()[:last]]
blocks=['1,2,3,4,6','5,7,8,9,11','10,12,13,15,16','14,17,18,19,22','20,21,23,24,25']
assert len(names)==117 and names[22]=='falcon'and names[-1]=='longspur'
def key(i):return 'cfScale'+str(i)
def raw(n):
 p=Path('versions/compact',n+'.cpp')
 z=p.read_text()
 assert re.findall(r'"ROUTE_RNG","([^"]*)"',z)==['12345']
 q,=map(float,re.findall(r'"ROUTE_TL","([^"]*)"',z))
 assert q in (4.75,4.86)
 return n+'_min'+(''if q==4.75 else '@'+str(round(3.39*q/4.75,6)))
prospects=['yoke:3','yoke:129','terrace:257','gyrfalcon_min']
def run():
 assert sorted(int(t)for s in blocks for t in s.split(','))==list(range(1,26))
 inputs=[x for x in json.load(open(b/'bayfield/manifest.json'))['cases']if not x['sibling']]
 assert len(inputs)==25
 for h in inputs:
  inp=b/'bayfield'/(h['id']+'.in')
  assert h['id'][6]=='0'and hashlib.sha256(inp.read_bytes()).hexdigest()==h['sha']
 arms=[raw(n)for n in names[first-1:last]if n not in anchors]
 assert len(arms)==93
 for i,block in enumerate(blocks):
  os.environ['PANEL']=block
  tag=key(i)
  trial(tag,'bayfield',0,arms+prospects,3.39,12345)
  with (d/(tag+'.csv')).open()as f:rows=list(csv.DictReader(f))
  assert len(rows)==500+len(prospects)*5 and min(float(r['points'])for r in rows)>0
  print('Finished',i,block,flush=True)
if __name__=='__main__':run()
