"""Build the clock replay audit directly from the saved programs' outputs."""
from common import *
from fixedwork import folder,inspect_runs
from html import escape
def build():
 d=json.load((k/'fixedwork.json').open())
 inspect_runs(d)
 inputs={r['id']:r for r in profiles('balance52',1)}
 assert set(d)==set(inputs)
 cases=[]
 for case in sorted(d):
  r=d[case];p=inputs[case]
  for role,(log,score,h) in r.items():
   path=folder/(case+'_'+role+'.out')
   assert digest(path)==h
   vals=list(map(int,path.read_text().split()))
   assert sorted(vals)==list(range(1,p['n']+1))
  first,recheck,replay,b=(r[x] for x in ['first','second','replay','alternative'])
  x,y=[int(t[0].split()[0])for t in [first,recheck]]
  cases.append(dict(instance=case,n=p['n'],first=x,second=y,clock_calls=int(first[0].split()[-1]),same_live=first[2]==recheck[2],same_replay=first==replay,points=first[1],again=recheck[1],live_change=recheck[1]-first[1],other_seed=b[1],other_change=b[1]-first[1],same_seed_b=first[2]==b[2],other_overflow=int(b[0].split()[-2])>int(b[0].split()[-1])))
 with (k/'fixedwork.csv').open('w')as out:
  w=csv.DictWriter(out,fieldnames=list(cases[0]));w.writeheader();w.writerows(cases)
 count=sum(not q['same_live']for q in cases)
 changed=sum(not q['same_seed_b']for q in cases)
 overflow=sum(q['other_overflow']for q in cases)
 mean=st.mean(abs(q['live_change'])for q in cases)
 seeds=st.mean(abs(q['other_change'])for q in cases)
 calls=sum(q['clock_calls']for q in cases)
 style=(k/'scoreboard.template').read_text().split('<style>')[1].split('</style>')[0]
 h=f'''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Clock replay · PathLK65</title><style>{style}
 .mono{{font-variant-numeric:tabular-nums}}th:first-child,td:first-child{{text-align:left}}summary{{cursor:pointer}}.notes{{max-width:88ch}}.s{{color:#186d57}}.d{{color:#aa4824}}article{{margin:18px 0}}</style>
 <main><header><div><span class="tag">LOCAL EXPERIMENT · PATHLK65</span><h1>Does the solver repeat?</h1><p>25 synthetic inputs, four runs each, one compiled program</p></div><a href="scoreboard.html">Official scores ↗</a></header>
 <div class="metrics">
 <section class="card"><span class="label">New clock readings</span><b>{count} / 25</b><small>Different routes with seed 12345</small></section>
 <section class="card"><span class="label">Recorded clock replay</span><b>25 / 25</b><small>Identical routes and counts</small></section>
 <section class="card"><span class="label">Mean absolute change</span><b>{mean:.5f}</b><small>Points per case with live timing</small></section>
 <section class="card"><span class="label">Same clock, new seed</span><b>{changed} / 25</b><small>Different routes with seed 8675309</small></section></div>
 <article><h2>Where the runs diverged</h2><p id="story">The two live attempts used the same time limit for each input. Each replay used the first attempt’s exact sequence of elapsed times. The score change below compares the second live attempt with the first.</p>
 <div class="chart"><table><thead><tr><th>Local case</th><th>First attempts</th><th>Second attempts</th><th>First score</th><th>Second score</th><th>Change</th><th>Replay</th></tr></thead><tbody>'''
 for row in cases:
  q=row['live_change']
  h+=f"""<tr><td>{escape(row['instance'])}</td><td>{row['first']:,}</td><td>{row['second']:,}</td><td>{row['points']:.5f}</td><td>{row['again']:.5f}</td><td class="{'s'if q>0 else 'd' if q<0 else ''}">{q:+.5f}</td><td>Exact</td></tr>"""
 h+=f'''</tbody></table></div></article><div class="notes"><h2>What the test isolates</h2>
 <p>Every 256 proposals the solver reads elapsed time. This affects the probability of accepting a move, the stage of the search and how much work fits. A single change to a move can change the entire rest of the route. I recorded {calls:,} time readings across the 25 initial runs and replayed them with the original seed. All 25 outputs matched byte for byte, including their corresponding attempt counts and acceptance counts.</p>
 <p>With seed 8675309 the mean absolute change was {seeds:.5f} points per case. In {overflow} of those runs the solver requested extra time readings and used a fixed increment of 0.5 ms after the trace ended. These local runs measure sensitivity. The two Codeforces submissions changed both seed and timing, so this test cannot assign a fraction of their gap to each.</p>
 <p><a href="fixedwork.csv">Download the case scores</a> · <a href="fixedwork.json">Inspect the route hashes and move counts</a></p></div></main></html>'''
 (k/'repeatability.html').write_text(h)
 print('calls',calls,'different',count,'clock MAE',mean,'seed MAE',seeds,'overflow',overflow)
if __name__=='__main__':build()
