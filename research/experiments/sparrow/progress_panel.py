"""Small, static table for the UI, sourced from the verified cohort."""
from pathlib import Path
import json
d=Path(__file__).parent
translations={'steps':'Moves tried per agent','accepted':'Moves accepted per agent','changed':'Changed links per agent','persistence':'Changed links per acceptance','improvements':'Intervals with a new high score','temperature':'Relative temperature','early':'Best score at 12% of search','second_half':'Gain after 55% of search','polish':'Gain from final optimization','finish':'Final local score','valid':'Share of samples with legal positions','last':'Time of latest record'}
def display():
 src=d/'progress_stability.json'
 if not src.exists():return ''
 data=json.loads(src.read_text())
 best=max(data[:9],key=lambda r:abs(r['groups'][0]['r']))
 out=['''<section class="panel" style="margin-bottom:16px"><h2>Do search statistics predict the official total?</h2>
<p>These measurements come from local copies of the first 63 solvers. Each copy ran on the same 50 generated inputs. The first three columns give correlations with Codeforces in chronological groups. The next two cover the 41 entries from Falcon to Robin. The last column compares the same measurement on two independent groups of 25 local cases.</p>
<div style="overflow-x:auto"><table style="min-width:705px"><thead><tr><th>Local measure</th><th>First 22</th><th>Next 29</th><th>Last 12</th><th>Later 41</th><th>Omit one version</th><th>Local agreement</th></tr></thead><tbody>''']
 for item in data:
  name=item['metric']
  if name not in translations:continue
  a,b,c,f=item['groups']
  out.append('<tr><td>'+translations[name]+'</td>')
  for v in [a,b,c,f]:
   u=v['r'];color='42,156,133'if u>=0 else '202,93,48'
   out.append('<td style="background:rgba(%s,%.2f)">%+.3f</td>'%(color,.02+abs(u)*.20,u))
  out.append('<td>%+.3f to %+.3f</td><td>%+.3f</td></tr>'%(f['lo'],f['hi'],f['reliable']))
 out.append('''</tbody></table></div><p style="margin:14px 0 0">Of nine prespecified search measures, the first 22 programs pointed most strongly to <b>'''+translations[best['metric']].lower()+'''</b>. The following two groups check whether the association held up. Move counts and the count of record intervals use logarithms. Samples are 8,192 proposals apart. Versions share code, so even a repeatable association does not establish cause.</p></section>''')
 return ''.join(out)
