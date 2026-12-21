"""Tables for the fixed 75-entry snapshot. Changing the selection
pool changes the question, so keep exact labels on every panel."""
from pathlib import Path
from html import escape
d=Path(__file__).parent
def display():
 p=d/'splits75.txt'
 if not p.exists():return ''
 rows=[l.split()for l in p.read_text().splitlines()[2:]]
 assert len(rows)==8
 names=[k.split()[1].capitalize() for k in (d/'runs.tsv').read_text().splitlines()]
 out=['''<section class="panel" style="margin-bottom:16px" id="splits">
<h2>How often does the winner repeat?</h2>
<p>Choose a program using its points on 12 judge tests. Measure its lead over the group average on the 13 remaining tests. Repeat for all 5,200,300 ways to split the 25 tests. Each second row removes the overall leader of that group and repeats the selection. Scores use the unrounded protocol scaled to 25 tests.</p>
<div style="overflow-x:auto"><table style="min-width:630px">
<thead><tr><th>Submissions</th><th>Excluded</th><th>Group leader</th><th>Same winner</th><th>Lead on 12</th><th>Lead on 13</th></tr></thead><tbody>''']
 for lo,hi,omit,lead,same,first,second,both,train,hold,ties in rows:
  label=names[int(lo)-1]+' to '+names[int(hi)-1]
  omit='None'if omit=='-'else omit.capitalize()
  out.append('<tr><td>%s</td><td>%s</td><td>%s</td><td>%.2f%%</td><td>%+.3f</td><td>%+.3f</td></tr>'%(escape(label),escape(omit),escape(lead.capitalize()),100*float(same),float(train),float(hold)))
 out.append('''</tbody></table></div><p style="margin-top:12px">Same winner means that independently selecting the best program on each side chose the same entry. The splits overlap, so the percentages only describe these preliminary cases. Even a high repeat rate leaves uncertainty about new instances. The earlier entry wins an exact tie.</p></section>''')
 p=d/'siblings75.txt'
 if not p.exists():return ''.join(out)
 data=p.read_text().splitlines()
 if len(data)<8:return ''.join(out)
 out.append('''<section class="panel" style="margin-bottom:16px" id="siblings"><h2>Can a local test choose between related versions?</h2>
<p>From Pochard through Munia, each experiment produced three versions. Each version ran on the same 50 generated cases. The last column measures how much a local winner gained over the average Codeforces score of its two siblings and itself. Choosing the best of the three on the judge itself would have gained %+.3f points on average.</p>
<div style="overflow-x:auto"><table style="min-width:650px"><thead><tr><th>Local measure</th><th>Overall r</th><th>Within group r</th><th>Adjusted p</th><th>Pairs</th><th>Best of three</th><th>Judge gain</th></tr></thead><tbody>'''%float(data[7].split()[-1]))
 for l in data[2:7]:
  *name,a,b,r,p,q,w,h,g,se=l.split()
  out.append('<tr><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>'%(escape(' '.join(name).capitalize()),a,r,q,w,h,g))
 out.append('''</tbody></table></div><p style="margin-top:12px">Within-group correlations subtract the average of each trio. Adjusted probabilities compare against the largest absolute correlation across five measures for all 1,679,616 ways to permute scores within each trio. This test assumes the three variants are interchangeable under the null hypothesis. I defined it after seeing most of the judge results.</p></section>''')
 return ''.join(out)
