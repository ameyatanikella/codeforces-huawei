"""Locked result. Verify every route and the recorded scores independently."""
import csv,math,hashlib,json,statistics as st
from pathlib import Path
from collections import defaultdict
from four import seeds
d=Path(__file__).parent
b=Path('bin/stride')
def load(name):return list(csv.DictReader((d/(name+'.csv')).open()))
def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def check(f,res):
 data=(b/'locked100'/(f+'.in')).read_bytes().split()
 n,initial,B=map(int,data[:3])
 jobs=[(float(data[i]),*map(int,data[i+1:i+4]))for i in range(3,3+4*n,4)]
 s=3+4*n;r=s+n*n;p=r+n*n;m=int(data[p]);p+=1
 a=[(int(data[k])-1,int(data[k+1])-1)for k in range(p,p+2*m,2)]
 lim=list(map(int,data[p+2*m:]))
 assert len(lim)==2*n
 q=math.fsum(row[0]for row in jobs)
 for key,v in res.items():
  seed,arm=key
  values=(b/'lockedpair'/f'{f}_{seed}_{arm}.out').read_bytes().split()
  assert len(values)==n and all(u.isdigit()for u in values)
  order=[int(x)-1 for x in values]
  assert sorted(order)==list(range(n))
  pos=[0]*n
  c=0;ctx=initial
  for k,i in enumerate(order,1):
   assert lim[2*i]<=k<=lim[2*i+1]
   pos[i]=k
   _,o,pin,pout=jobs[i];c+=pin*ctx+pout*o;ctx+=o
  assert all(pos[x]<pos[y]for x,y in a)
  assert c==int(v['cost'])<=B==int(v['budget'])
  arcs=[i*n+j for i,j in zip(order,order[1:])]
  gain,risk=(math.fsum(float(data[off+l])for l in arcs)for off in (s,r))
  denom=q+100*(n-1)
  pts=100*((q+gain)/denom if denom else 1)*math.exp(-c/B-.002*risk)
  assert abs(pts-float(v['points']))<1e-8
def make():
 src=json.loads((d/'finals_draw.json').read_text())['cases']
 assert len(src)==100
 for line in (b/'lockedpair/cmd.txt').read_text().splitlines()[1:]:
  k,h=line.split()
  assert digest(b/('temporelease-cpu'if k=='tempo'else'gemtest-cpu'))==h
 rec=defaultdict(dict)
 for v in load('lockedpair'):
  tag=v['case'];z=int(v['seed']),v['arm']
  assert z not in rec[tag]
  rec[tag][z]=v
 assert set(rec)=={c['id']for c in src}
 by=defaultdict(list)
 absolute=defaultdict(list)
 with (d/'locked_cases.csv').open('w',newline='') as f:
  w=csv.writer(f)
  w.writerow(['case','family','tempo','attachment','delta','worst_seed_delta',*seeds])
  for c in src:
   key=c['id'];arm=rec[key]
   assert len(arm)==8 and digest(b/'locked100'/(key+'.in'))==c['sha']
   check(key,arm)
   for k in ('tempo','gem'):absolute[k].append([float(arm[i,k]['points']) for i in seeds])
   x,y=[absolute[k][-1]for k in ['tempo','gem']]
   v=[st.mean(x)-st.mean(y),min(x)-min(y),*[a-b for a,b in zip(x,y)]]
   by[c['profile']].append(v)
   w.writerow([key,c['profile'],st.mean(x),st.mean(y),*v])
 assert len(by)==25 and all(len(v)==4 for v in by.values())
 a=[[st.mean(q)for q in zip(*v)]for v in by.values()]
 totals=list(map(sum,zip(*a)))
 error=2.064*5*st.stdev(v[0]for v in a)
 wins=sum(t[0]>1e-8 for t in a);losses=sum(t[0]<-1e-8 for t in a)
 cases=[v[0]for w in by.values()for v in w]
 with (d/'locked_results.csv').open('w',newline='') as f:
  w=csv.writer(f)
  w.writerow(['mean25','worst25',*seeds,'lo95','hi95','families_won','families_lost','cases_won','cases_lost','min_case_delta','max_case_delta','minimum_leave_one_out'])
  w.writerow([*totals,totals[0]-error,totals[0]+error,wins,losses,sum(t>1e-8 for t in cases),sum(t< -1e-8 for t in cases),min(cases),max(cases),min(totals[0]-t[0]for t in a)])
 with (d/'locked_absolute.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['solver','mean100','worst_seed100','lowest_total','lowest_case',*seeds])
  for k,mx in absolute.items():
   sums=list(map(sum,zip(*mx)))
   w.writerow([k,st.mean(sums),sum(map(min,mx)),min(sums),min(map(min,mx)),*sums])
 print('Verified 800 outputs independently. Delta25, worst and seeds',*[round(x,5)for x in totals])
def report():
 r=load('locked_results')[0]
 v=lambda k:float(r[k])
 n=sum(v(str(i))>0 for i in seeds)
 return f"""Locked 100-case check
---------------------
After the Tempo submission both sources were frozen for the last check.
Each of 25 modeled families supplied four new siblings. These inputs
were excluded from development. The judge inputs are hidden, so the
model cannot establish how closely it matches the 100 official siblings.
Both programs ran with 2.0 process CPU seconds and the same four seeds.
This isolates search quality from differences in Windows timekeeping.
A separate Python check verified all 800 outputs, including every
window, precedence relation, bill and score. See locked_stats.py.

Tempo minus the attachment on the equivalent 25-case scale
Mean                  {v('mean25'):+.3f}
Mean of case minima   {v('worst25'):+.3f}
Approx. 95% interval  {v('lo95'):+.3f} to {v('hi95'):+.3f}
Seed differences      {' '.join(f"{v(str(i)):+.3f}" for i in seeds)}
Positive seeds        {n}/4
Families won / lost   {r['families_won']} / {r['families_lost']}
Cases won / lost      {r['cases_won']} / {r['cases_lost']}
Single-case range     {v('min_case_delta'):+.3f} to {v('max_case_delta'):+.3f}

The interval uses the 25 family means as clusters. All totals and
seed minima use matched inputs. See locked_results.csv for the summary,
locked_absolute.csv for 100-case totals and locked_cases.csv for paired
differences. Reproduce with finals_dry_run.py in a fresh run directory.
"""
if __name__=='__main__':make()
