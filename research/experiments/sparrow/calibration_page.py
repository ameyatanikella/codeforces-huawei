"""Build an offline record of the two pre-specified transfer checks."""
from scale_tools import *
from step_map import extra
from scale_check import write_table
def summaryrows(series,actual):
 return [dict(id=key,**rank_metrics(row,actual))for key,row in series.items()]
def dashboard():
 scale=json.load(open(d/'scale95_frozen.json'))
 checks=json.load(open(d/'scale95_holdout.json'))
 same=json.load(open(d/'steps_holdout.json'))
 pid=scale['rule']
 u=scale['predictions'];a=same['pred']
 maps=dict(estimate=u[pid],simple=u['raw_on_record'],explore=u['joint'],avg=u['mean'],fixed=a['case_rank'],mix=a['combined'])
 titles=dict(estimate='Timed · '+pid,simple='Dunlin + change',explore='Combined features*',avg='Historical mean',fixed='Equal attempts',mix='Half and half')
 y=labels(117)
 ids={v[1]:v[0]for t in (d/'runs.tsv').read_text().splitlines()[:117]if (v:=t.split())}
 comparisons={v['solver']:v for v in csv.DictReader(open(d/'vs_dunlin_kagu.csv'))}
 def duel(q,k):
  return '/'.join(comparisons[q][k+'_'+t]for t in ['wins','losses','ties'])
 rows=[dict(program=v,submission=ids[v],actual=y[v],dunlin=duel(v,'dunlin'),kagu=duel(v,'kagu'),repeat=duel(v,'kagu_repeat'),**{k:h[v] for k,h in maps.items()})for v in end]
 results=summaryrows({k:[h[n]for n in end]for k,h in maps.items()},[y[n]for n in end])
 for x in results:
  print('%16s'%x['id'],' '.join('%+.3f'%v for v in list(x.values())[1:]))
 assert len(rows)==24
 for i,k in [(0,pid),(1,'raw_on_record'),(2,'joint'),(3,'mean')]:
  assert {a:v for a,v in results[i].items()if a!='id'}==checks['holdout'][k]
 assert {a:v for a,v in results[-1].items()if a!='id'}==same['metrics']['combined']
 forward=[dict(program=q,timed=u[pid][q],explore=u['joint'][q],fixed=a['case_rank'][k],mix=a['combined'][k])for k,q in extra.items()]
 for r in forward:print(r['program'],*(f'{x:.3f}'for x in list(r.values())[1:]))
 write_table('cf_backtest24.csv',rows)
 write_table('cf_backtest_metrics.csv',results)
 write_table('cf_backtest_forward.csv',forward)
 data=dict(rows=rows,metrics=results,title=titles,prospects=forward,selected=pid,err=checks['err90'])
 out=(d/'calibration_template.html').read_text().replace('@@PAYLOAD@@',json.dumps(data,separators=(',',':')))
 path=d/'judge_calibration.html'
 if path.exists():assert path.read_text()==out
 else:
  with path.open('x')as f:f.write(out)
 import subprocess as sp
 script=out.split('<script>')[1].split('</script>')[0]
 sp.run(['node','--check'],input=script,text=True,check=True)
 print('Verified scores, shared comparisons and JS syntax.')
if __name__=='__main__':dashboard()
