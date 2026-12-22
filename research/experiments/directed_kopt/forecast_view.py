"""Prospective comparisons only. Match generated inputs with themselves and judge rows with themselves."""
from prospective import *
def emit():
 report_lab()
 scores=dataset()
 out=[]
 for r in csv.DictReader((k/'comparison_log.csv').open()):
  arm=r['arm'];frozen=json.load((k/'forecasts'/(arm+'.json')).open())
  if 'duplicate' in r['verdict'] or 'reconstructed' in r['when']:continue
  method=r['when'] if r['when']!='pending' else 'complete'
  if {'lkmix_a','lkcarrier_a'}.intersection(frozen['panels']):method='timing exception'
  if arm in scores:assert frozen['source']==digest(root/'versions/compact'/(arm+'.cpp'))
  info=dict(name=arm.replace('pathlk','PathLK'),label=arm[6:],date=frozen['created'],method=method,panels=list(frozen['panels']),**frozen['estimate'])
  info.update(official=float(r['official']) if r['official']else None,score=scores.get(arm,{}).get('shown'),id=scores.get(arm,{}).get('id'))
  out.append(info)
 out.sort(key=lambda x:x['date'])
 for a in out:
  assert abs((a['dunlin']+a['spoonbill']+a['grouped'])/3-a['points'])<1.e-9
  assert a['positive']+a['negative']<=a['families']
 w=[a for a in out if a['official']is not None]
 print('prospective sample',len(w))
 for q in ['points','vote','scaled','drop','dunlin','spoonbill','grouped']:
  x,y=zip(*[(a[q],a['official'])for a in w])
  comparisons=[(a-c)*(b-d)for i,(a,b)in enumerate(zip(x,y))for c,d in list(zip(x,y))[:i]]
  print(q,round(st.correlation(x,y),3),sum(z>0 for z in comparisons),sum(z!=0 for z in comparisons))
 text=(k/'forecast.template').read_text().replace('@@RUNS@@',json.dumps(out,separators=(',',':')))
 assert '@@RUNS'not in text
 (k/'forecast.html').write_text(text)
if __name__=='__main__':emit()
