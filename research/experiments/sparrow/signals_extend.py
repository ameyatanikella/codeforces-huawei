"""Include complete sparse and dense slices and the prospective comparison."""
from pathlib import Path
d=Path(__file__).parent
p=d/'signals.template'
s=p.read_text()
assert 'id="predictability"' not in s
s=s.replace('<section class="panel" id="findings">','''<section class="panel" id="predictability" style="margin-bottom:16px"><h2>How well did each signal hold up?</h2>
<p>Each entry shows the correlation with Codeforces and the percentage of pairs ranked correctly. The first three rows use the same 28 programs. In the next rows, both the programs and the local benchmark change.</p>
<div style="overflow-x:auto"><table style="min-width:530px"><thead><tr><th>Comparison</th><th>Cases</th><th>Mean score</th><th>Lower cost</th><th>Average rank</th></tr></thead>
<tbody id="signalrows"></tbody></table></div>
<p style="margin:14px 0 0">Choose a comparison above to inspect individual results. Sparse inputs have at most one precedence constraint per agent on average. Dense inputs have more than one. This division is exploratory.</p>
</section>
<section class="panel" id="findings">''')
s=s.replace("const startGroup=",'''const numberPair=(g,k)=>{
 const u=g.x[k],v=g.keys.map(n=>data.runs[n][0]);
 let same=0,pairs=0;
 for(let i=0;i<u.length;i++)for(let j=0;j<i;j++){
  const a=(u[i]-u[j])*(v[i]-v[j]);same+=a>0;pairs+=a!==0;
 }
 return signed(cor(u,v))+' · '+(100*same/pairs).toFixed(1)+'%';
};
for(const g of data.groups){
 if(!['Initial comparison','Both new sets','100 follow-up cases'].includes(g.name)&&g.group!=='Forward test')continue;
 const r=document.createElement('tr');
 for(const a of [g.name,g.n,numberPair(g,'score'),numberPair(g,'lower bill'),numberPair(g,'rank')]){
  const td=document.createElement('td');td.textContent=a;r.appendChild(td);
 }
 el('signalrows').appendChild(r);
}
const startGroup=''')
s=s.replace('It appears when at least 12 new scored entries have a complete shared benchmark.','The 24-version comparison includes the first 12. Those two estimates share observations.')
p.write_text(s)
p=d/'signals.py';s=p.read_text()
assert 'slice_by_density' not in s
s=s.replace('kind,all_scores):','kind,all_scores,slice_by_density=None):')
s=s.replace(' x=raw(cells,keys)',''' if slice_by_density:
  from degrees import matrix
  links=matrix(tags,keys)
  cells={k:v for k,v in cells.items()if (links[k][0]<=1)==(slice_by_density=='sparse')}
  assert len(cells)>=3
 x=raw(cells,keys)''')
s=s.replace(' for n in [12,24]:',""" def subgroups(label,tags,start,end):
  for part in ['sparse','dense']:
   v=dataset(label+' · '+part,tags,start,end,'Precedence comparison',a,part)
   if v:s.append(v)
 subgroups('100 follow-up cases',['juniperV','juniperM','wakeF','wakeD'],22,50)
 for n in [12,24]:""")
s=s.replace('   if v:s.append(v);break','''   if v:
    subgroups('Next '+str(n),pair,51,51+n)
    s.append(v)
    break''')
compile(s,str(p),'exec')
p.write_text(s)
