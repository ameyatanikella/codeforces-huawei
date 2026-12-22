"""Add the external test to the original 24-program report. Preserve
the first comparison as a timestamped standalone file."""
from pathlib import Path
import csv,statistics as st,json,subprocess as sp,os,sys
d=Path(__file__).parent
def read(name):
 return list(csv.DictReader((d/(name+'.csv')).open()))
def current():
 base=d/'judge_calibration.html';snapshot=d/'judge_calibration_first24.html'
 if not snapshot.exists():
  orig=base.read_text()
  assert 'These 24 releases' in orig and 'external-trial'not in orig
  with snapshot.open('x')as f:f.write(orig)
 final=(d/'external_work_metrics.csv').is_file()
 cohort='external_work'if final else'external'
 results=[r for r in read(cohort+'_metrics')if r['series']=='all']
 methods={'joint':'Combined features','progress':'Timed · progress','mean':'Historical mean','raw_on_record':'Dunlin + change','wins':'Timed win rate','fixed':'Equal attempts','mix':'Half and half'}
 vals=read(cohort+'_test')
 estimates=read('cf_backtest24')
 assert len(vals)==31 and len(estimates)==24
 early={r['id']:float(r['pairs'])for r in read('cf_backtest_metrics')}
 first=dict(progress='estimate',raw_on_record='simple',joint='explore',mean='avg',fixed='fixed',mix='mix')
 rows=[]
 def pct(n):return '%.1f%%'%(n*100)
 for r in results:
  k=r['method']
  if k not in methods:continue
  pairs=[(float(x['actual'])-float(y['actual']),float(x[k])-float(y[k]))for i,x in enumerate(vals)for y in vals[:i]if x['actual']!=y['actual']]
  accuracy=lambda q:st.mean(1. if a*b>0 else .5 if a*b==0 else 0. for a,b in q)
  check=accuracy(pairs)
  assert abs(check-float(r['pairs']))<1e-7
  close=accuracy([(a,b)for a,b in pairs if abs(a)<=.15])
  first_group=pct(early[first[k]])if k in first else '—'
  rows.append('<tr>'+''.join('<td>'+v+'</td>'for v in [methods[k],first_group,'<strong>'+pct(check)+'</strong>',pct(close),'%.3f'%float(r['mae']),'%+.3f'%float(r['top25_gain'])])+'</tr>')
 split={r['cohort']:r for r in read('reliability')}
 section='''<section id="external-trial" style="margin-top:18px;border-left:4px solid #ba7238;padding:4px 17px 8px;background:#fffdfa">
<h2 style="margin-top:5px">A second test on 31 other releases</h2>
<p>The combined model fell from 77.2% correct pairs to 53.1%. Among releases separated by up to 0.15 official points, it chose correctly 47.5% of the time. The earlier result overstated how reliably it can pick a winner.</p>
<div class="scroll" style="margin-top:13px"><table><thead><tr><th>Method</th><th>First 24</th><th>Other 31</th><th>Close pairs</th><th>Mean absolute error</th><th>Top quarter gain</th></tr></thead><tbody>'''+''.join(rows)+'''</tbody></table></div>
<p class="caption">The two group columns show pair accuracy. The last three columns use only the other 31 releases. Their official scores varied less across programs. Across 1,500 splits of the 25 judge cases into two groups, the average correlation between the two sets of scores was <b>%.3f</b> for the first 24 and <b>%.3f</b> for the other 31. The splits overlap.</p>
<a href="%s_test.csv">Other 31 forecasts</a> &nbsp; <a href="external_plan.txt">Test plan</a> &nbsp; <a href="reliability.csv">Judge split results</a></section><h2>First replay · 24 releases</h2>'''%(float(split['recent_24']['split_r']),float(split['external_31']['split_r']),cohort)
 html=snapshot.read_text()
 i=html.index('<p>These 24 releases')
 html=html[:i]+section+html[i:]
 html=html.replace('* The combined-features model looked promising after inspecting the test. It needs a future check.', '* The combined model was flagged after inspecting the first test. Its weaker second result appears above.').replace('Future submissions will test whether it holds up.', 'The result did not repeat in the separate 31-release group.')
 temp=d/('judge_calibration_'+cohort+'.html')
 if temp.exists():assert temp.read_text()==html
 else:
  with temp.open('x')as f:f.write(html)
 assert '<section id="external-trial"'in html and len(rows)>=5
 assert base.read_text()==snapshot.read_text()or base.read_text()==html or base.read_text()==(d/'judge_calibration_external.html').read_text()
 base.write_text(html)
 sp.run(['node',d/'calibration_ui_check.js'],check=True)
 print(cohort,len(rows),'methods, direct checks complete')
if __name__=='__main__':current()
