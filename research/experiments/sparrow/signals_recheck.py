"""Extend the comparison by inputs, retaining the first two panels
as the original forward study. Add second group when complete."""
from pathlib import Path
d=Path(__file__).parent
p=d/'signals.py';s=p.read_text()
k=' for n in [12,24]:'
assert 'Six panels'not in s and s.count(k)==1
s=s.replace(k,''' tags='bondC bondL resinA resinH quarryW quarryA'.split()
 for lo,hi,title in [(22,51,'Earlier 29'),(51,63,'Next 12'),(22,63,'All later 41')]:
  add(title+' · 150 cases',tags,lo,hi,'Six panels')
 for n in [12,24]:''')
s=s.replace("    s.append(v)\n    break",'''    s.append(v)
    if n==24:
     add('First 12 on both new sets',pair,51,63,'New comparison')
     add('Second 12 on both new sets',pair,63,75,'New comparison')
     add('Falcon to Munia',pair,22,75,'New comparison')
    break''')
s=s.replace('Falcon to Munia',"Falcon to '+list(a)[74].capitalize()+'")
s=s.replace('capitalize()+\'\',pair','capitalize(),pair')
compile(s,str(p),'exec')
t=d/'signals.template';q=t.read_text()
k="&&g.group!=='Forward test')continue;"
assert k in q
q=q.replace(k,"&&!['Forward test','Six panels','New comparison'].includes(g.group))continue;")
p.write_text(s)
t.write_text(q)
