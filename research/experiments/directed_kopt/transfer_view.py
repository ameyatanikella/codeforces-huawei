"""Frozen analysis at 22 versions. Later results show separately in the
candidate table to keep validation outcomes out of the correlation estimates."""
from generalize import *
def render():
 x=list(csv.DictReader((k/'predictions_2.csv').open()))
 c={r['feature']:{u:float(v)for u,v in r.items()if u!='feature'} for r in csv.DictReader((k/'correlation_2.csv').open())}
 truth_now=truth()
 labels={'dunlin':'Dunlin','kaguc':'Kagu','spoonbill':'Spoonbill','judge403035776':'Grouped Spoonbill'}
 rows=[]
 for r in x:
  t=r.pop('version')
  y=r.pop('official_minus_D')
  r={a:float(v)for a,v in r.items()}
  if y:assert abs(truth_now[t]-float(y))<1.e-7
  rows.append(dict(id=t,label=labels.get(t,t.replace('pathlk','PathLK').replace('dunlin','Dunlin ')),actual=truth_now.get(t),frozen=bool(y),**r))
 assert len(rows)==30 and sum(r['frozen'] for r in rows)==22
 source=(k/'transfer.template').read_text().replace('@@ROWS@@',json.dumps(rows,separators=(',',':'))).replace('@@CORR@@',json.dumps(c,separators=(',',':')))
 assert '@@'not in source
 (k/'transfer.html').write_text(source)
 print('analysis group',sum(r['frozen']for r in rows),'additional verdicts',sum(not r['frozen']and r['actual']is not None for r in rows))
if __name__=='__main__':render()
