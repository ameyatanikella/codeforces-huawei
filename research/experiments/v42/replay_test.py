"""Post-process saved baseline paths. Each delta is measured on an identical input and order."""
from panel import base,data,competing
from pathlib import Path
import subprocess as sp,sys,os,csv,concurrent.futures as cf,statistics as st,time,random
tag,label,*modes=sys.argv[1:]
rows=list(csv.DictReader((data/(tag+'.csv')).open()))
arms=list(dict.fromkeys(r['arm'] for r in rows))
src={'slope':Path('bin/v36_study/slope'),'shadow':Path('research/experiments/research_v20/bench_shadow_holdout')}.get(tag,base/tag)
dest=base/label
dest.mkdir(exist_ok=True)
def one(t):
 row,mode=t
 name=row['name']
 f=src/(name+'.in')
 old=base/tag/(name+'.'+str(arms.index(row['arm']))+'.out')
 out=dest/(old.name+'.'+mode)
 s,r,tl=mode.split('_')
 key=base/('replay' if int(s)<3 else 'polish')
 assert set(map(int,old.read_bytes().split()))==set(range(1,1+int(f.open().readline().split()[0])))
 p=sp.run([key],input=f.read_bytes()+b'\n'+old.read_bytes()+b'\n',capture_output=True,check=True,env={**os.environ,'ROUTE_TL':tl,'EXP':s,'RAD':r},timeout=4)
 out.write_bytes(p.stdout)
 seconds=float(p.stderr)
 def score(q):
  res=sp.check_output([base/'scorer',f,q],text=True)
  assert 'valid: yes' in res
  return float(res.split('points: ')[1])
 before=float(row['score'])
 assert abs(score(old)-before)<1.e-9
 after=score(out)
 assert after>=before-1.e-9
 return (name,row['profile'],row['arm'],mode,before,after,round(after-before,10),seconds)
jobs=[(row,m) for row in rows if row['arm'] in ('v38_original','v36d') for m in modes]
random.Random(36994).shuffle(jobs)
work=[]
with cf.ThreadPoolExecutor(6)as pool:
 for i in range(0,len(jobs),30):
  while competing():time.sleep(2)
  block=list(pool.map(one,jobs[i:i+30]))
  if competing():
   while competing():time.sleep(2)
   block=list(pool.map(one,jobs[i:i+30]))
  work.extend(block)
with (data/(label+'.csv')).open('w')as f:
 w=csv.writer(f);w.writerow('name profile arm mode before after delta seconds'.split());w.writerows(work)
for m in modes:
 for ref in ('v38_original','v36d'):
  q=[e for e in work if e[2]==ref and e[3]==m]
  d,t=zip(*[e[-2:] for e in q]);print(label,m,ref,len(d),'wins',sum(x>0 for x in d),'delta',round(25*st.mean(d),5),'max',round(max(d),6),'ms',round(1000*st.mean(t),2),round(1000*max(t),2))
