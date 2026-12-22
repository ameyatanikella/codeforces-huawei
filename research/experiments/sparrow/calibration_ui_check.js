// DOM-free smoke test of the offline report's rendering calculations.
const fs=require('fs'),assert=require('assert'),vm=require('vm');
const html=fs.readFileSync(__dirname+'/judge_calibration.html','utf8');
const js=html.match(/<script>([\s\S]*?)<\/script>/)[1];
const controls=Object.fromEntries(Array.from(html.matchAll(/id="([^"]+)"/g),m=>[m[1],{innerHTML:'',textContent:'',value:'time'}]));
const document={getElementById:id=>controls[id],querySelectorAll:()=>[]};
vm.runInNewContext(js,{document},{timeout:1000});
const options=Array.from(controls.rules.innerHTML.matchAll(/data-key="([^"]+)"/g),m=>m[1]);
assert.equal(options.length,6);
let count=0;
for(const key of options){
 controls.rules.onclick({target:{dataset:{key}}});
 assert.equal((controls.plot.innerHTML.match(/<circle/g)||[]).length,24);
 assert.equal((controls.models.innerHTML.match(/<tr/g)||[]).length,6);
 for(const method of ['time','pred','actual','error']){
  controls.order.value=method;controls.order.onchange();
  const rows=controls.receipts.innerHTML;
  assert.equal(new Set(Array.from(rows.matchAll(/submission\/(\d+)/g),m=>m[1])).size,24);
  const values=rows.split('</tr>').slice(0,-1).map(q=>Array.from(q.matchAll(/<td(?: class="\w+")?>(?:<b>)?([+-]?\d+\.\d{3})/g),m=>+m[1]));
  const idx={actual:1,pred:0,error:2}[method];
  if(idx!=null){let a=values.map(v=>method==='error'?Math.abs(v[idx]):v[idx]);assert(a.every((v,i)=>!i||v<=a[i-1]+.00101))}
  for(const ele of Object.values(controls))assert(!/NaN|undefined|Infinity/.test(ele.innerHTML+ele.textContent));
  count++;
 }
}
console.log(count,'method and sort combinations, 24 links per view.');
