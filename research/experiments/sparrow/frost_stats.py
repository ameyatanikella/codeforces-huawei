from pathlib import Path
import csv,sys,collections,statistics as st
b=Path('bin/sparrow');d=Path(__file__).parent
agg=collections.defaultdict(list);valid=[]
for tag in sys.argv[1:]:
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  a=r['name']
  if not a.startswith('frost:'):continue
  assert float(r['points'])>0
  lines={l.split()[0]:list(map(float,l.split()[1:]))for l in (b/tag/(r['case']+'_'+a+'.log')).read_text().splitlines()if l.startswith(('frost ','glaze '))}
  if int(a.split(':')[1])&16:valid.append(lines['frost'])
  elif 'glaze' in lines:agg[tag].append(lines['glaze'])
if valid:
 t=list(map(sum,zip(*valid)))
 print('checked runs',len(valid),'moves',int(t[2]),'full',int(t[3]))
 for j,c in enumerate('zero cleared added persistent free'.split()):
  print('%-10s %5.2f%% moves  %5.2f%% slots'%(c,100*t[4+2*j]/t[2],100*t[5+2*j]/sum(t[5::2])))
if agg:
 for key,v in list(agg.items())+[('all',sum(agg.values(),[]))]:
  if len(v)<2:continue
  print(key,len(v),int(sum(x[0]for x in v)),'groups, mean log speed and SE')
  print('  '.join('%d=%+.2f(%.2f)'%(j,st.mean(x),st.stdev(x)/len(x)**.5) for j,x in enumerate(list(zip(*v))[3::2],1)))
