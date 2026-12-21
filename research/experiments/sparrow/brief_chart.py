"""Generate a short headline for the latest complete forward panel."""
from pathlib import Path
h=Path(__file__).with_name('signals.template')
q=h.read_text()
assert q.count('<div class="controls">')==1 and 'id="shortreading"'not in q
q=q.replace('<div class="controls">','<p id="shortreading" style="max-width:930px;margin:14px 0 18px" hidden></p>\n<div class="controls">')
p='function show(){'
assert q.count(p)==1
q=q.replace(p,'''if(latest>=0){
 const g=data.groups[latest],s=el('shortreading');
 const y=g.keys.map(k=>data.runs[k][0]),r=m=>signed(cor(g.x[m],y));
 const lf=document.createElement('a');lf.textContent='Compare the first 51 versions';lf.href='#group';
 lf.onclick=()=>{el('group').value=data.groups.findIndex(x=>x.name==='All first 51');el('adjust').checked=el('adjustTrio').checked=false;show()};
 s.textContent='In the latest comparison of '+g.keys.length+' versions on '+g.n+' local cases, the correlation with Codeforces was '+r('score')+' for mean points, '+r('rank')+' for mean rank and '+r('lower bill')+' for lower cost. ';
 s.appendChild(lf);s.append(' to see how much of the early correlation came from the change in search strategy.');s.hidden=false;
}
function show(){''')
h.write_text(q)
