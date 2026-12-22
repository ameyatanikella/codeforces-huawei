const fs=require('node:fs')
const text=fs.readFileSync(__dirname+'/transfer.html','utf8'),js=text.split('<script>')[1].split('</script>')[0]
const vals={},document={getElementById(id){return vals[id]??={value:id==='metric'?'scaled':'all',selectedOptions:[{text:'Score'}]}}}
const {rows,draw,pick,corr}=Function('document',js+'\nreturn {rows,draw,pick,corr}')(document)
let checks=0
for(const metric in corr)for(const group of ['all','top']){
 vals.metric.value=metric;vals.group.value=group
 let list=rows.filter(x=>x.frozen).sort((x,y)=>y.actual-x.actual).slice(0,group==='all'?22:16)
 let wins=0,n=0
 for(let i=0;i<list.length;i++){
  for(let j=0;j<i;j++)wins+=.5+.5*Math.sign((list[i][metric]-list[j][metric])*(list[i].actual-list[j].actual)),n++
  pick(list[i].id)
  if(!vals.focus.innerHTML.includes(list[i].label)||vals.plot.innerHTML.includes('NaN')||vals.plot.innerHTML.split('<circle').length!==list.length+1||vals.later.innerHTML.split('<tr class').length!==9)throw Error('view')
  checks++
 }
 if(Math.abs(wins/n-corr[metric][group+'_pair'])>1.e-8)throw Error('pairs')
}
console.log('Matched predictions and chart selection checks passed',checks)
