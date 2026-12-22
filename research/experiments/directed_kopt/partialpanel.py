"""Pre-verdict snapshot for a panel that is still in progress.

All completed comparisons at the snapshot are included. Future tests,
incomplete cases, and official results cannot enter the saved summary.
"""
from common import *
from preflight import checkrelease
import prospective as prospect
from collections import defaultdict
from datetime import datetime,timezone
def freeze(name,tag):
 prospect.check_timing([tag])
 checkrelease(name)
 assert name not in prospect.dataset()
 meta=json.load((g/tag/'info.json').open())
 data=defaultdict(dict)
 for r in csv.DictReader((f/(tag+'.csv')).open()):
  data[tag,r['id']][r['tag']]=r
 complete={i:r for i,r in data.items()if set(r)==set(meta['tags'])}
 assert 12<=len(complete)<=25
 dst=k/'forecasts'/(name+'_'+tag+'.csv')
 with dst.open('x') as out:
  w=None
  for row in complete.values():
   for r in row.values():
    if w is None:w=csv.DictWriter(out,fieldnames=r.keys());w.writeheader()
    w.writerow(r)
 original=prospect.read
 try:
  prospect.read=lambda _:complete
  x=prospect.observe(name,[tag])
 finally:prospect.read=original
 x['panels'][tag]['table']=digest(dst)
 x['panels'][tag]['snapshot']=dst.name
 record=dict(arm=name,created=datetime.now(timezone.utc).isoformat(),status_at_creation='first %d complete inputs'%len(complete),**x)
 with (k/'forecasts'/(name+'.json')).open('x')as out:json.dump(record,out,indent=1)
 print('pre-verdict only',name,x['estimate'])
 prospect.report_lab()
if __name__=='__main__':freeze(*sys.argv[1:])
