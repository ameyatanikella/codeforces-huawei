"""Render the independent confirmation test, including abstentions."""
from pathlib import Path
d=Path(__file__).parent
def display():
 labels={'score':'Mean points','rank':'Mean rank','bill':'Lower cost'}
 names={'63':'Falcon to Robin','75':'Pochard to Munia','75fresh':'Same 24, new cases','99':'Next 24'}
 out=['''<section class="panel" style="margin-bottom:16px" id="confirm">
<h2>When does a lead on local cases travel?</h2>
<p>Each comparison uses two equal groups of generated cases. First, choose the program with the higher local result in group one. Then keep only pairs that favored the same program in both groups by at least one standard error of the paired difference. Ties in the official totals or either local group are excluded.</p>
<div style="overflow-x:auto"><table style="min-width:740px"><thead><tr><th>Programs</th><th>Measure</th><th>First group</th><th>Both groups</th><th>Accuracy</th><th>Judge gap</th><th>Drop one program</th></tr></thead><tbody>''']
 for tag,name in names.items():
  p=d/('confirm'+tag+'.txt')
  if not p.exists():continue
  block=[];use=False
  for line in p.read_text().splitlines():
   t=line.split()
   if len(t)>4 and t[3] in ('all','trios'):
    use=t[3]=='all';label=name+(' without Swan'if t[5]=='swan'else'')
    continue
   if not use or t[0]not in labels:continue
   if t[1]=='first':first=t[3]+'/'+t[2]
   if t[1:3]!=['both','1SE']or t[3]=='.':continue
   m,w,rate,g,low,high=t[3:9]
   out.append(f'<tr><td>{label}</td><td>{labels[t[0]]}</td><td>{first}</td><td>{w}/{m}</td><td>{rate}%</td><td>{float(g):+.3f}</td><td>{float(low):+.3f} to {float(high):+.3f}</td></tr>')
 out.append('''</tbody></table></div>
<p style="margin-top:12px">The two fractions count correctly predicted pairs among those considered. Accuracy and the average official lead of the predicted winner use the stricter rule. The last column recomputes that lead after dropping each program in turn. With 41 programs and 150 cases, dropping Robin and Auk together left 38 correct out of 75 by mean points. Those two omissions were chosen after the comparison to show its sensitivity. The pairs share programs and the same judge tests.</p></section>''')
 return ''.join(out)
if __name__=='__main__':print(display().count('<tr>'))
