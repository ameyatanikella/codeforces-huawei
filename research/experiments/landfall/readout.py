"""Compute a compact trace from the measured trials and the official ledger."""
from pathlib import Path
import csv,decimal,statistics as st,sys,hashlib
p=Path(__file__).parent
def rows(x):return list(csv.DictReader((p/(x+'.csv')).open()))
def file(x):return (p/(x+'.csv')).exists()
def table(ss,fields):
 n=[max(len(str(q))for q in a)for a in zip(fields,*ss)]
 return '\n'.join('  '.join(str(a).ljust(b)for a,b in zip(r,n)).rstrip()for r in [fields]+ss)
def official():
 output=[]
 for x in sorted(p.glob('[0-9]*.csv')):
  a=rows(x.stem)
  if len(a)!=25 or 'submission'not in a[0]:continue
  score=sum(round(decimal.Decimal(q['points']),3)for q in a)
  output.append([a[0]['version'],a[0]['submission'],score,max(int(z['time_ms'])for z in a),max(int(z['mem_mb'])for z in a)])
 return table([['tempo_g23','402752446','913.070',4734,53]]+output,['Source','Submission','Score','Peak ms','Peak MB'])
def locked():
 if not file('bay_stats'):return ''
 rs=rows('bay_stats')
 data=[[r['variant'],*['%+.5f'%float(r[k])for k in ('delta25','delta_worst25','91711','160823','425699','931423','lo95','hi95')],r['wins']+' / '+r['losses']]for r in rs[1:]]
 total=sum(int(r['legal'])for r in rows('coverage'))
 return """Independent validation after submission
---------------------------------------
Tempo, Eddy and Tidal were frozen after the first five submissions
for a separate four-seed check on 100 fresh
instances. The four instances in each family use the same modeled size.
All three versions received 2.0 process CPU seconds per input with
seeds different from development. Figures are paired changes from
Tempo on the equivalent 25-case scale. Worst compares each solver's
minimum per instance. The final columns count family wins and losses.

"""+table(data,['Source','Mean','Worst','91711','160823','425699','931423','Low','High','W / L'])+"""

The independent validator checked all 1,200 outputs, including their
token bill and objective. The model approximates hidden families and
cannot predict the actual final standings. See bay_stats.csv and
bay_deltas.csv. The recorded runs in coverage.csv include these held-out
checks. They total """+f"{total:,}"+""" legal outputs. See releases.csv for exact
submitted sources, file hashes, scores and links.

"""
def comparison():
 ss=[]
 for group in ['land_first','trigains','beamgains','rankgains','flowgains','snowhold','rimemean','rimehold','deltagains','shoalgains','newgains','tidehold','slotgains','slotcheck','taxcheck','washresults']:
  if not file(group):continue
  for a in rows(group):
   if a['variant']=='proof':continue
   cols='delta25 delta_worst25 12345 87643 236639 731509 lo95 hi95'.split()
   ss.append([a['variant'],a['expt'],a['reference'],*['%+.4f'%float(a[k])for k in cols]])
 return table(ss,['Arm','Cohort','Control','Mean','Worst','12345','87643','236639','731509','Low','High'])
def proof():
 ss=[]
 for name in ['snow_A','snow_B','rime_A','rime_B','fjord_A']:
  if not file(name+'_samewalk'):continue
  a=rows(name+'_samewalk')
  assert len(a)==200
  ss.append([name,len(a),sum(float(r['delta'])>1e-8 for r in a),sum(float(r['delta'])< -1e-8 for r in a),'%+.6f'%(25*st.mean(float(r['delta'])for r in a))])
 return table(ss,['Build','Runs','Better','Worse','Mean'])
def stress():
 ss=[]
 for name in sorted(p.glob('*_limits.csv')):
  arm=name.stem[:-7]
  for suffix in ['guard','_cliffs','_density']:
   q=[v for v in rows(arm+suffix) if v['arm']==arm]
   valid=sum(0<=int(v['cost'])<=int(v['budget']) and float(v['points'])>0 for v in q)
   ss.append([arm+suffix,len(q),valid,round(max(float(v['time'])for v in q),4)])
 return table(ss,['Suite','Runs','Legal','Max wall s'])
print('''Tempo follow-up on Codeforces 2291A
===================================

'''+official()+'''

Displayed totals sum the 25 individually rounded case scores.
The account's other submissions are outside this experiment.

'''+locked()+'''Method
------
The control uses the source of submission 402752446, frozen in
tempo_402752446.cpp. All research variants start at solver_tempo.cpp.
The development groups each have two independent draws from each of 25
modeled families. The public judge does not expose the original inputs.
These are synthetic approximations. See coast50.json, frost50.json and
delta50.json for seeds, input hashes, counts, sizes and budget properties.
The development comparisons below pair every instance across four solver
seeds using an equal 1.7 process CPU seconds. The default submission timer is unchanged.
The early A groups use coast50, snow_B and rime_B use frost50.
delta_A uses delta50. fjord_A and fjord_B use fjord50 and ice50
respectively, with their own JSON manifests. Slots A and B use delta50
and cut50 respectively. The repeat arm is a second copy of Tempo.
Taxes A uses ice50 and taxes B uses a fresh draw named price50.
Salt A uses salt50 for the repair cost reuse test.
The numerical scale sums mean differences over the 25 families. Worst
uses each solver's minimum over the four seeds on each instance. Low and
High are approximate 95% intervals from 25 paired family means. The
intervals do not correct for testing several variants.

'''+comparison()+'''

Findings
--------
Land saves the last distinct legal route just before the final Trellis.
Neither reseeding nor a price reset was introduced. It lost on four
seeds in the timed test. With a fixed archive, only two of 200 paired
Trellis solves benefited, both on one seed. See direct_endpoint.csv.
The stage recordings in stage.csv found final polish gains once in
192 eligible trials. The first Trellis and Band improved 78 and 77.
The three modeled cases corresponding to 18, 22 and 25 had remaining
budget of at least 12%, 45% and 34% respectively in that replay, with
no polish gains. This cannot diagnose the real preliminary inputs.

Tack and Gimbal change how the third cut is selected. Buoy and Back
change beam retention and direction. Azi and Radar reprice the incoming
edge list or remove its occupied predecessor. Wake and Eddy revisit
window-rejected rotations. Eddy computes a lower bound from the two
moved endpoints and uses the existing repair chain with the original
acceptance draw. It changes no time limit, family gate or fitted weight.
No code branches on an input identity, preliminary score or test number.

Frost (snow) uses spare time for multi-step exchanges after both polish
calls. Rime also prunes impossible longer moves, avoids an exhausted
second pass and varies the breadth and length of the extra exchanges.
Shoal tries a stable partition that moves window-blocked jobs with
their dependent jobs. It lost on three of four seeds. Fjord combines
Eddy with Rime without any new numerical search parameters.
The following comparisons use the same search trajectory, saving
the legal order immediately before the additional exchanges. The
independent C++ scorer evaluates both orders. These within-run estimates
isolate the extra step from the timing noise in the full comparisons.

'''+proof()+'''

Safety
------
Guard runs cut seven budgets by 2% and 5% and use ROUTE_TL=4.0.
Cliffs and density check both sides of size, edge count and mobility
thresholds across four seeds. See *_limits.csv for signed changes.
All times below include process launch. Legal means the independent
scorer checked the complete permutation, DAG, windows and token bill.

'''+stress())
for name in ['eddy','frost','rime','fjord','canal','tidal','estuary']:
 f=Path('versions/compact')/(name+'.cpp')
 if f.exists():
  x=f.read_bytes()
  print(name,len(x)+x.count(b'\n'),'bytes with CRLF',hashlib.sha256(x).hexdigest())
if (p/'extra.txt').exists():print('\n'+(p/'extra.txt').read_text())

if file('coast_stats'):
 a=rows('coast_stats')
 print('''
Combined budget and repair trial
--------------------------------
Estuary combines the two changes to Tempo made in Eddy and Tidal.
They differ from the original at two places in anneal(). No weights
or thresholds were changed. This test uses another 100 cases of four
independent draws per family and four fresh solver seeds. Each solver
received 1.7 seconds of process CPU. The changes below are relative
to Tempo. See coast_stats.csv, coast_deltas.csv and coast100.json.
''')
 print(table([[r['variant'],*['%+.5f'%float(r[k])for k in ('delta25','delta_worst25','53431','267851','510817','836357','lo95','hi95')],r['wins']+' / '+r['losses']]for r in a[1:]],['Source','Mean','Worst','53431','267851','510817','836357','Low','High','W / L']))
 if (p/'estuary_note.txt').exists():print('\n'+(p/'estuary_note.txt').read_text())
