"""Build a self-contained score comparison from the returned judging protocols."""
from common import *
from decimal import Decimal as D,ROUND_HALF_UP
from collections import defaultdict
def dataset():
 data=defaultdict(dict)
 for row in csv.DictReader(open('research/results/official_results.csv')):
  name=row['version'];n=int(row['test']);assert n not in data[name]
  data[name][n]=D(row['points'])
 out={}
 def add(tag,key,idx,label,score=None):
  rec=data[key];assert sorted(rec)==list(range(1,26)),key
  vals=[rec[i] for i in range(1,26)]
  rounded=sum(x.quantize(D('.001'),rounding=ROUND_HALF_UP) for x in vals)
  if score is None:score=rounded
  if abs(D(score)-rounded)>D('.0011'):raise ValueError((tag,score,rounded))
  out[tag]=dict(label=label,shown=float(score),id=idx,v=list(map(float,vals)))
 for idx,n,score,*etc in csv.reader((k.parent/'sparrow'/'runs.tsv').open(),delimiter='\t'):
  if n in ('kagu','dunlin','spoonbill'):add(n,n+'_g23',idx,n.title(),score)
 add('v38','v38_original_g23','402522968','Original v38','912.874')
 add('kagu2','kagu_repeat402987961_g23','402987961','Kagu repeat')
 for idx,name,score,*etc in csv.reader((f/'official.tsv').open(),delimiter='\t'):
  label={'dunlin00a':'Dunlin repeat','spoonbillb':'Spoonbill repeat','donor95957':'PathLK65 · suffix donor'}.get(name,name.replace('pathlk','PathLK').replace('dunlin','Dunlin '))
  if name.startswith('confirm'):label='PathLK'+name[7:]+' second seed'
  add(name,name+'_g23',idx,label,score)
 for idx,name,score,*etc in csv.reader((k/'external.tsv').open(),delimiter='\t'):
  if idx in ['403035776','403036636']:add(idx,name,idx,'Spoonbill grouped'+(' repeat' if idx=='403036636'else ''),score)
 def average(tag,label,names):
  out[tag]=dict(label=label,v=[st.mean(x)for x in zip(*(out[n]['v']for n in names))])
 average('control','Dunlin and Spoonbill · four-run mean',['dunlin','dunlin00a','spoonbill','spoonbillb'])
 average('du','Dunlin · two-run mean',['dunlin','dunlin00a'])
 average('sp','Spoonbill · two-run mean',['spoonbill','spoonbillb'])
 average('kg','Kagu · two-run mean',['kagu','kagu2'])
 for name in list(out):
  if name.startswith('confirm'):
   num=name[7:]
   average('mean'+num,'PathLK'+num+' · two-run mean',['pathlk'+num,name])
 return out
def build():
 info=dataset()
 html=(k/'scoreboard.template').read_text()
 assert html.count('RUN_RECORDS')==1
 dst=k/'scoreboard.html'
 dst.write_text(html.replace('RUN_RECORDS',json.dumps(info,separators=(',',':'))))
 print(dst,len(info),'series')
if __name__=='__main__':build()
