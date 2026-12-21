"""One row per official receipt. Attach a dataset only when all
versions and all 25 independent cases per named panel are present."""
from predict import *
import json
def dataset(label,tags,start,end,kind,all_scores,slice_by_density=None):
 if end>len(all_scores) or not all((d/(tag+'.csv')).exists()for tag in tags):return
 keys=list(all_scores)[start:end]
 if any(t.startswith('observe')for t in tags):
  from resample import fields
  data={t:dict(enumerate(next(iter(fields([t],keys).values()))))for t in tags}
 else:data={t:panel(t,keys)for t in tags}
 if not all(len(m)==25 and all(len(q)==len(keys)for q in m.values())for m in data.values()):return
 cells={(t,p):s for t,m in data.items()for p,s in m.items()}
 if slice_by_density:
  from degrees import matrix
  links=matrix(tags,keys)
  cells={k:v for k,v in cells.items()if (links[k][0]<=1)==(slice_by_density=='sparse')}
  assert len(cells)>=3
 x=raw(cells,keys)
 cols={}
 for key,scale in [('lower bill',10000),('score',25),('lower risk',500),('quality',10000),('rank',1),('zscore',1),('stable',25)]:
  m=st.mean(x[key])
  cols[key]=[round((v-m)*scale,7)for v in x[key]]
 return dict(name=label,tags=tags,n=len(cells),group=kind,keys=keys,x=cols,trios=start>=51 and (start-51)%3==0 and (end-start)%3==0)
def build():
 a=order0();old=receipts(51)
 ref={}
 for row in (d/'runs.tsv').read_text().splitlines():
  i,k,v,*_=row.split()
  ref[k]=[float(v),i]
 s=[]
 def add(*args):
  v=dataset(*args,a)
  if v:s.append(v)
 add('Initial comparison',['rowanP','rowanT'],22,50,'Exploratory')
 add('Tight budgets',['juniperV'],22,50,'New cases')
 add('Mixed budgets',['juniperM'],22,50,'New cases')
 add('Both new sets',['juniperV','juniperM'],22,50,'New cases')
 add('100 follow-up cases',['juniperV','juniperM','wakeF','wakeD'],22,50,'Replication')
 for title,m,n in [('All first 51',0,51),('Before Falcon',0,22),('Falcon onward',22,51)]:
  add(title,['wakeF','wakeD'],m,n,'Common cases')
 def subgroups(label,tags,start,end):
  for part in ['sparse','dense']:
   v=dataset(label+' · '+part,tags,start,end,'Precedence comparison',a,part)
   if v:s.append(v)
 subgroups('100 follow-up cases',['juniperV','juniperM','wakeF','wakeD'],22,50)
 probes=['bondC','bondL','observeL','observeM']
 for m,n,title in [(22,50,'Falcon to Teal'),(51,63,'Pochard to Robin'),(22,63,'Falcon to Robin')]:
  add(title+' · 100 cases',probes,m,n,'Matched programs')
 add('Falcon to Teal · 250 cases',['rowanP','rowanT','juniperV','juniperM','wakeF','wakeD']+probes,22,50,'Matched programs')
 tags='bondC bondL resinA resinH quarryW quarryA'.split()
 for lo,hi,title in [(22,51,'Earlier 29'),(51,63,'Next 12'),(22,63,'All later 41')]:
  add(title+' · 150 cases',tags,lo,hi,'Six panels')
 for n in [12,24]:
  for pair in [tuple(row.split())for row in ((d/'signal_panels.txt').read_text().splitlines()if (d/'signal_panels.txt').exists()else [])]:
   v=dataset('Next '+str(n)+' versions',pair,51,51+n,'Forward test',a)
   if v:
    subgroups('Next '+str(n),pair,51,51+n)
    s.append(v)
    if n==24:
     add('First 12 on both new sets',pair,51,63,'New comparison')
     add('Second 12 on both new sets',pair,63,75,'New comparison')
     add('Falcon to '+list(a)[74].capitalize(),pair,22,75,'New comparison')
    break
 if len(a)>=99:
  pair=('coveB','coveS')
  add('Pochard to Munia · fresh cases',pair,51,75,'New comparison')
  add('Versions 76 to 99',pair,75,99,'Forward test')
 assert s and len(s[0]['keys'])==28
 from signals_cost import contributions
 forward=[v for v in s if v['group']=='Forward test']
 changes=contributions(forward[-1]['tags'],forward[-1]['keys'],a)if forward else []
 payload=dict(runs=ref,groups=s,changes=changes)
 source=(d/'signals.template').read_text().replace('RECEIPT_DATA',json.dumps(payload,separators=(',',':')))
 from progress_panel import display
 token='<section class="panel" id="findings">'
 from winners_panel import display as winners
 from confirm_panel import display as confirmed
 from selection_test import display as selections
 from omit_control import display as omitted
 source=source.replace(token,selections()+omitted()+confirmed()+winners()+display()+token)
 if (d/'transfer_panel.html').exists():
  head='<section class="panel" id="decomp"'
  source=source.replace(head,(d/'transfer_panel.html').read_text()+head)
 dest=d/'signals.html' 
 dest.with_suffix('.pending').write_text(source);dest.with_suffix('.pending').replace(dest)
 print(len(a),'receipts',[(q['name'],q['n'])for q in s])
if __name__=='__main__':build()
