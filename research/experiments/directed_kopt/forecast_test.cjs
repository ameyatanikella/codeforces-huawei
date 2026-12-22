const fs = require('node:fs'),assert=require('node:assert/strict')
const html=fs.readFileSync(__dirname+'/forecast.html','utf8'),js=html.split('<script>')[1].split('</script>')[0]
let vals={}
let doc={getElementById(id){return vals[id]??={value:'points',selectedOptions:[{textContent:'Gain'}],children:[],querySelectorAll(){return []}}}}
let {data,render,show,summarize}=Function('document',js+'\nreturn {data,render,show,summarize}')(doc)
const methods=['points','vote','drop','scaled','dunlin','spoonbill','grouped']
let count=0
for(let strict of [true,false])for(let m of methods){
 vals.strict.checked=strict
 vals.measure.value=m;render()
 let list=data.filter(q=>(!strict||q.method==='complete')&&q.official!==null)
 assert.equal((vals.viz.innerHTML.match(/<circle /g)||[]).length,list.length)
 assert.equal((vals.rows.innerHTML.match(/href=/g)||[]).length,list.length)
 assert(!/NaN|undefined/.test(vals.viz.innerHTML+vals.rows.innerHTML+vals.stats.innerHTML))
 let predicted=summarize(list,m)
 let a=0,n=0
 for(let u of list){
  show(u);assert(vals.notes.textContent.includes(u.name))
  for(let v of list)if(v.official>u.official&&v[m]!==u[m]){a+=v[m]>u[m];++n}
  ++count
 }
 assert.equal(predicted.correct,a);assert.equal(predicted.total,n)
}
console.log('Forecast comparisons and labels checked',count)
