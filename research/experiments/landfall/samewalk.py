from pathlib import Path
from collections import defaultdict
import csv,sys,subprocess,math,statistics as st
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent;b=Path('bin/stride')
seeds=[12345,87643,236639,731509]
def audit(tag):
 dest=b/(tag+'_before');dest.mkdir(exist_ok=True)
 folder=(b/tag/'cmd.txt').read_text().splitlines()[0].split()[2]
 def job(row):
  f=row['case'];key=int(row['seed'])
  fn=f+'_'+str(key)+'_'+row['arm']
  times,order=(b/tag/(fn+'.log')).read_text().splitlines()
  start,v0,v1,stop=map(float,times.split())
  p=dest/(fn+'.out');p.write_text(order.strip()+'\n')
  s=subprocess.check_output([b/'score',b/folder/(f+'.in'),p],text=True)
  assert s.startswith('valid: yes')
  pts=float(s.split()[-1]);x=float(row['points'])
  assert 0<=int(row['cost'])<=int(row['budget']) and x+1e-9>=pts and abs(math.exp(v1-v0)*pts-x)<1e-7
  return [f,key,pts,x,x-pts,start,stop]
 with ThreadPoolExecutor(5)as pool:
  z=list(pool.map(job,[row for row in csv.DictReader((d/(tag+'.csv')).open()) if row['arm']=='proof']))
 assert len(z)==200
 with (d/(tag+'_samewalk.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['case','seed','before','after','delta','start','end']);w.writerows(z)
 a=defaultdict(list)
 for r in z:a[r[0]].append(r)
 delta=25*st.mean(r[4]for r in z)
 worst=25*st.mean(min(x[3]for x in t)-min(x[2]for x in t)for t in a.values())
 by=[25*st.mean(r[4]for r in z if r[1]==k)for k in seeds]
 print(tag,'before/after',len(z),'changed',sum(r[4]>1e-9 for r in z),'mean25',round(delta,6),'worst',round(worst,6),'seeds',*[round(a,6)for a in by],'time',max(r[6]for r in z))
if __name__=='__main__':
 for t in sys.argv[1:]:audit(t)
