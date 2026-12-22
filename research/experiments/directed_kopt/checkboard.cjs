const fs=require('node:fs')
const data=fs.readFileSync(__dirname+'/scoreboard.html','utf8')
const fields={}
const document={getElementById(id){return fields[id]??={}}}
const logic=data.split('<script>')[1].split('</script>')[0]
const api=Function('document',logic+'\nreturn {runs,byScore,report,el}')(document)
const {runs,byScore,el}=api
console.log('Default',el('a').value,el('score').textContent,el('delta').textContent,el('win').textContent,el('trim').textContent)
if(el('b').value!=='pathlk47')throw new Error('reference')
for(const key of ['lead','latest','last47','last65']){
 el(key).onclick()
 const a=runs[el('a').value],b=runs[el('b').value]
 const shown=Number(el('delta').textContent.replace('−','-'))
 if(!Number.isFinite(shown)||Math.abs(a.v.reduce((v,p,i)=>v+p-b.v[i],0)-shown)>.000051)throw new Error(key)
}
let n=0
for (const a of byScore)for (const b of Object.keys(runs)) {
 el('a').value=a
 el('b').value=b
 api.report()
 let check=()=>{
  let vals=Array.from(el('rows').innerHTML.matchAll(/<tr><td>(\d+)<\/td>/g),row=>Number(row[1]))
  if(vals.length!==25||new Set(vals).size!==25||el('rows').innerHTML.includes('NaN'))throw new Error(a+b)
  if(a===b&&el('win').textContent!=='0 / 0 / 25')throw new Error('self')
 }
 check()
 el('sort').onclick()
 check()
 el('sort').onclick()
 n++
}
console.log(n,'comparisons checked')
