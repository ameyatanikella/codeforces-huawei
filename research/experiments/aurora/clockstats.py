from pathlib import Path
import csv,statistics as st
p=Path(__file__).parent
with (p/'clocks.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('suite variant runs mean_cpu maximum_cpu mean_virtual_wall maximum_virtual_wall'.split())
 for panel in ['timedelay','clocktest']:
  data=list(csv.DictReader((p/(panel+'.csv')).open()))
  for variant in ['original','sundial']:
   cpu=[]
   for r in data:
    if r['arm']!=variant:continue
    assert 0<=int(r['cost'])<=int(r['budget'])
    nm='_'.join(r[k]for k in ('case','seed','arm'))
    t,s=map(float,(Path('bin/stride')/panel/(nm+'.log')).read_text().split())
    assert t<=1.8
    cpu.append(t)
   assert len(cpu)==200
   w.writerow([panel,variant,len(cpu),st.mean(cpu),max(cpu),1.25*st.mean(cpu),1.25*max(cpu)])
