from pathlib import Path
import csv,sys
d=Path(__file__).parent
b=Path('bin/sparrow')
for tag in sys.argv[1:]:
 rows=list(csv.DictReader((d/(tag+'.csv')).open()))
 assert all(float(q['points'])>0 for q in rows)
 lines=[]
 unit='juniper' if tag.startswith('juniper')else 'rowan_safe' if 'Safe' in tag else 'rowan'
 for f in sorted((b/tag).glob('*_'+unit+'.log')):
  p=f.with_suffix('.samples')
  x=next(l for l in f.read_text().splitlines()if l.startswith(('juniper ' if unit=='juniper' else 'rowan ')))
  it,sample,g,t,checked,win,a=map(int,x.split()[1:])
  assert g==checked
  assert 0<=a<=win<=t and t>=2*g and 0<=a<=g
  assert p.stat().st_size==t*(38+11)*4,(f,t)
  lines.append([it,sample,g,t,checked,win,a])
 assert len(lines)==len([r for r in rows if r['name']==unit])
 values=list(map(sum,zip(*lines)))
 print(tag,len(lines),values)
 assert values[2]>=1000
