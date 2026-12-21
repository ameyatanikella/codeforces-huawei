"""Add a second, explicit comparison using only related versions.
Predefine the next data panels in chronological order."""
from pathlib import Path
d=Path(__file__).parent
p=d/'signals.py';s=p.read_text()
h=d/'signals.template';q=h.read_text()
def change(a,b):
 global q
 assert q.count(a)==1,(a,q.count(a));q=q.replace(a,b)
assert s.count('group=kind,keys=keys,x=cols')==1 and 'trios='not in s
s=s.replace('group=kind,keys=keys,x=cols','group=kind,keys=keys,x=cols,trios=start>=51 and (start-51)%3==0 and (end-start)%3==0')
key=' assert s and len(s[0]'
assert s.count(key)==1
s=s.replace(key,''' if len(a)>=99:
  pair=('coveB','coveS')
  add('Pochard to Munia · fresh cases',pair,51,75,'New comparison')
  add('Versions 76 to 99',pair,75,99,'Forward test')
'''+key)
change('#within{','#within,#relatives{')
change('#within label{','#within label,#relatives label{')
change('#within label input{','#within label input,#relatives label input{')
change('<div class="grid"><section class="panel" id="plot">','''<div id="relatives" style="display:none"><label><input type="checkbox" id="adjustTrio">Compare each version with the other two in its experiment</label><small>Center both axes on each trio’s average and count only pairs from the same trio.</small></div>
<div class="grid"><section class="panel" id="plot">''')
change("center=all&&el('adjust').checked;", "pool=g.trios&&el('adjustTrio').checked,center=pool||(all&&el('adjust').checked);")
change(" el('within').style.display=all?'flex':'none';"," el('within').style.display=all?'flex':'none';el('relatives').style.display=g.trios?'flex':'none';")
change("center?'Codeforces points vs generation mean'", "pool?'Codeforces points vs trio mean':center?'Codeforces points vs generation mean'")
change("center?'Change from own generation'", "pool?'Change from own trio':center?'Change from own generation'")
change("const norm=q=>center?", "const norm=q=>pool?q.map((x,i)=>x-mean(q.slice(i-i%3,i-i%3+3))):center?")
change("for(let j=0;j<i;j++){let d=(x[i]", "for(let j=0;j<i;j++){if(pool&&Math.floor(i/3)!==Math.floor(j/3))continue;let d=(x[i]")
change("center?'Within generations'", "pool?'Within related trios':center?'Within generations'")
change("(center?' vs generation  ·  '", "(pool?' vs trio  ·  ':center?' vs generation  ·  '")
change("el('adjust').onchange=show;el('group').onchange=()=>{el('adjust').checked=false;show()}", "el('adjustTrio').onchange=show;el('adjust').onchange=show;el('group').onchange=()=>{el('adjustTrio').checked=false;el('adjust').checked=false;show()}")
change("const startGroup=data.groups.findIndex(g=>g.name==='All first 51');","const latest=data.groups.map(x=>x.group).lastIndexOf('Forward test'),startGroup=latest>=0?latest:data.groups.findIndex(g=>g.name==='All first 51');")
change("for(const a of [g.name,g.n,numberPair","for(const a of [g.name,g.n,numberPair")
change(" el('signalrows').appendChild(r);", """ const a=document.createElement('a');a.href='#group';a.textContent=g.name;
 a.onclick=()=>{el('group').value=data.groups.indexOf(g);el('adjust').checked=el('adjustTrio').checked=false;show()};
 r.cells[0].replaceChildren(a);
 el('signalrows').appendChild(r);""")
compile(s,str(p),'exec')
p.write_text(s);h.write_text(q)
