from pathlib import Path
import csv,statistics as st
def load(name):
 t=Path('research/experiments/v52/fam')/(name+'.csv')
 d={(r['case'],r['seed']):float(r['points']) for r in csv.DictReader(t.open())}
 assert len(d)==36 and min(d.values())>0
 return d
controls=[load(f) for f in ('base','base2','base3')]
fresh=[load(f) for f in ('ref82','ref82b')]
ref={k:st.mean(d[k] for d in controls) for k in controls[0]}
now={k:st.mean(d[k] for d in fresh) for k in controls[0]}
print('| Arm | vs guide | SE | vs new v38 mean | p03 | p10 | p23 |')
print('|---|---:|---:|---:|---:|---:|---:|')
for x in '''ref82 ref82b ctrl82 local82 far82 fast82 bank83 long83 short83 live84 dual84 slow84 mix84 temp85 slow85 hot85 meet86 wide86 fast86 archive88 dense88 slow88 skip88 multi89 fast89 slow89 long89 dynamic90 fresh90 stable90 decay90 ratio91 flex91 link91 counter91'''.split():
 d=load(x)
 g={k:d[k]-ref[k] for k in ref}
 v=[st.mean(g.values()),st.stdev(g.values())/6,st.mean(d[k]-now[k] for k in d)]+[st.mean(g[k] for k in g if k[0].startswith(p)) for p in ('p03','p10','p23')]
 print('|',x,'|',' | '.join('%+.4f'%y for y in v),'|')
