"""Lock an instrumented pilot observation before the judge scores a release.

This requires reconstructing both sources and comparing them exactly with
the recorded generator. The executable, clocks and diagnostics can differ.
"""
from prospective import *
from preflight import checkrelease
def same(name,version,mode,panel,source,pilot):
 checkrelease(name)
 assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==source
 assert (k/(version+'.cpp')).read_text()==pilot
 meta=json.load((g/panel/'info.json').open())
 assert meta['exes'][version+':'+str(mode)]==digest(g/version)
 data=read([panel]);assert len(data)==25
 rows=[];arm=version+':'+str(mode)
 for (_,c),r in data.items():
  cur=float(r[arm]['points'])
  pt=lambda u:float(r[u]['points'])
  ref=[(pt('dunlin')+pt('dunlin~'))/2,pt('spoonbill'),pt('judge403035776')]
  gap=[cur-v for v in ref]
  z=st.mean(gap)/(.012+st.pstdev([pt(x)for x in ['dunlin','dunlin~','spoonbill','judge403035776']]))
  rows.append([25*st.mean(gap),z,st.mean((v>1.e-7)-(v< -1.e-7)for v in gap),*[25*v for v in gap]])
 x=list(zip(*rows))[0]
 summary=dict(zip('points scaled vote dunlin spoonbill grouped'.split(),map(st.mean,zip(*rows))))
 summary.update(families=25,inputs=25,se=st.stdev(x)/5,drop=st.mean(sorted(x)[:-1]),positive=sum(v>1.e-6 for v in x),negative=sum(v< -1.e-6 for v in x))
 record=dict(arm=name,created=datetime.now(timezone.utc).isoformat(),status_at_creation='pilot '+arm,source=digest(root/'versions/compact'/(name+'.cpp')),panels={panel:dict(index=digest(g/panel/'info.json'),table=digest(f/(panel+'.csv')))},estimate=summary)
 print(name,summary)
 assert name not in dataset()
 with (k/'forecasts'/(name+'.json')).open('x')as out:json.dump(record,out,indent=1)
 report_lab()
if __name__=='__main__':
 import likelihood
 same('pathlk54','lklikely',1,'lklikely_a',likelihood.build(1),likelihood.build())
