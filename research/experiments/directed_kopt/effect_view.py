"""Compact, self-contained display of the independent factorial contrasts."""
from common import *
import html
labels={
 'two_strings':('Exchange two blocks','Move two disjoint strings together in the first 71% of the walk.'),
 'shuttle':('Carry one block','Temporarily take a block out, replace another block with it, then continue until the route closes.'),
 'history_walk':('Follow recent exchanges','Build a short search around the moves recently proposed.'),
 'corridor':('Fill a weak link','Look up blocks that could fit between two jobs using a recent snapshot.'),
 'sweep':('Scan changed endpoints','Try a range of displacements from endpoints that changed since the last scan.'),
 'credit':('Learn a repair score','Update an estimate of the chances of repairing a weak connection after successes and failures.'),
 'reopen':('Continue after a rescue','Try up to eight more improvements on a rescued route with the initial random allowance already spent.'),
 'high_gate':('Attempt more rescues','Raise the target rate of attempts on rejected moves from 0.52 to 0.94 times the stage multiplier.'),
 'more_changes':('Raise initial activity','Increase the multiplier on the target rate of changes from 1.54 to 2.13.'),
 'slow_cooling':('Slow the cooling','Raise the target activity at the end from 3.9% to 8.6% of the starting target.'),
 'strong_relief':('Discount weak links more','Increase the coefficient of the temporary rebate on weak edges from 0.68 to 0.985.'),
 'long_relief':('Keep relief active longer','Move the cutoff for recomputing weak link rebates from 85% to 97.7% of the walk.'),
 'early_turn':('Reverse the search earlier','Begin alternating the route orientation at 29% of the walk instead of 47%.'),
 'strong_price':('Penalize cost more at the start','Increase the multiplier on the extra price of a token from 0.035 to 0.68.'),
 'late_window':('Delay window pressure','Use the cube of elapsed fraction in the window penalty schedule instead of raising it to 1.5.'),
 'more_depth':('Search deeper chains','Raise the maximum continuation depth from 8 to 15.')
}
def data(tag):
 path=k/('effects_'+tag+'.csv')
 if not path.exists():return {}
 rows={r['factor']:{t:float(v)for t,v in r.items()if t!='factor'}for r in csv.DictReader(path.open())}
 assert set(rows)==set(labels)
 return rows
def render():
 one,two,both=map(data,['lkortho_a','lkortho_b','combined'])
 assert len(one)==16
 use=both or one
 if both:
  for name in use:assert abs(both[name]['delta']-(one[name]['delta']+two[name]['delta'])/2)<1e-9
 n=int(use['credit']['count']);many=bool(both)
 def pct(a):return 50+min(49,max(-49,180*a))
 def dot(x,cl='dot'):return f'<span class="{cl}" style="left:{pct(x):.2f}%"></span>'
 def draw(name):
  v=use[name];m=v['delta'];r=v['se']*(2.01 if many else 2.064);adjust=v['max_adjusted_p']
  color='#036856'if m>=0 else '#ad3c23'
  shape=f'<span class="ci" style="left:{pct(m-r):.2f}%;width:{pct(m+r)-pct(m-r):.2f}%"></span>'+dot(m)
  second=f"{two[name]['delta']:+.3f}"if many else '—'
  title,hint=labels[name]
  return f"""<tr style="--c:{color}"><td><details><summary>{html.escape(title)}</summary>{html.escape(hint)}</details></td>
  <td>{one[name]['delta']:+.3f}</td><td>{second}</td><td class="plot"><div aria-label="Interval {m-r:+.3f} to {m+r:+.3f}">{shape}</div></td>
  <td class="num">{m:+.3f}</td><td>{int(v['positive'])}/{n}</td><td class="{'yes' if adjust<.05 else ''}">{adjust:.3f}</td></tr>"""
 rows='\n'.join(draw(name)for name in sorted(use,key=lambda x:-use[x]['delta']))
 hits=[labels[q][0]for q in use if use[q]['max_adjusted_p']<.05]
 story=('Factors passing the 5% test across all 16 comparisons include '+', '.join(hits)+'.' if hits else 'No change cleared the 5% threshold across all 16 comparisons.')
 phase='Both independent groups are complete.' if many else 'The first group is complete. The second uses 25 fresh inputs.'
 text=f"""<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
 <title>Routing • controlled experiments</title><style>
 *{{box-sizing:border-box}}body{{margin:0;background:#f4f6fa;font:15px/1.55 -apple-system,BlinkMacSystemFont,Arial,sans-serif;color:#182e44;font-variant-numeric:tabular-nums}}
 main{{max-width:1120px;margin:auto;padding:32px 18px}}h1{{letter-spacing:-1px;font-size:clamp(25px,4vw,36px);margin:10px 0}}p{{margin:10px 0}}a{{color:#23599b}}article{{border-radius:15px;background:white;border:1px solid #d8e2ec;padding:14px 18px;overflow:auto;margin:20px auto}}table{{width:100%;border-collapse:collapse;text-align:right;min-width:780px;font-size:14px}}td,th{{padding:9px;border-bottom:1px solid #e3eaf1}}th{{font-size:13px;color:#51657b}}td:first-child,th:first-child{{text-align:left;width:27%}}th:nth-child(4){{text-align:center}}.num{{font-weight:700;color:var(--c)}}.plot{{width:27%}}.plot div{{position:relative;height:19px;background:linear-gradient(to right,transparent 49.7%,#97abba 49.7%,#97abba 50.3%,transparent 50.3%)}}.ci,.dot{{position:absolute;display:block;background:var(--c)}}.ci{{height:3px;top:8px;opacity:.48}}.dot{{top:4px;border-radius:100%;width:11px;height:11px;transform:translateX(-50%)}}.yes{{font-weight:700;background:#e8f3f5}}details{{font-size:13px;color:#53677c}}summary{{font-size:14px;color:#163451;cursor:pointer}}summary:focus-visible{{outline:2px solid #275bc9}}small{{color:#4b6179}}.notes{{max-width:880px}}
 </style><main><a href="scoreboard.html">← Official results</a><h1>Which changes help?</h1>
 <p>{n} synthetic inputs × 32 combinations · {32*n:,} measured searches plus controls</p>
 <p>{phase} {story}</p>
 <article><small>Select a change for its definition. Positive values favor that change. Estimates are in points per 25 cases.</small>
 <table><thead><tr><th>Change</th><th>Group A</th><th>Group B</th><th>Loss ← 0 → Gain</th><th>Effect</th><th>Wins</th><th>Adjusted p</th></tr></thead>
 <tbody>{rows}</tbody></table></article><div class="notes">
 <p>On each input, each change appears in 16 combinations and is absent from 16. Every pair of settings occurs equally often. Each difference averages over the other settings. The random assignment changes with each input.</p>
 <p>The bars show approximate 95% intervals across inputs for individual effects. The final column uses 4,096 random sign flips across inputs and adjusts for looking at 16 effects at once. Small p-values help prioritize replication. Wins count inputs with a positive average difference.</p>
 <p>The controls include two separate runs of the original v38 and Dunlin, plus v36d, Spoonbill, PathLK47 and PathLK65. Combining effects can change the outcome. Standalone releases get separate tests.</p></div></main></html>"""
 assert text.count('<summary>')==16 and text.count('class="plot"')==16
 (k/'effects.html').write_text(text)
 print(n,story)
if __name__=='__main__':render()
