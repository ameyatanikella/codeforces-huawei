import csv,statistics as st,math
from collections import defaultdict
from pathlib import Path
from bench import read
def evaluate(keys, control='summit'):
 d=defaultdict(list)
 for tag,k in keys:
  a=read(tag)
  assert set(a[k])==set(a[control])==set(a['repeat'])
  for f,v in a[k].items():
   d[f[:3]].append(v-.5*(a[control][f]+a['repeat'][f]))
 assert len(d)==25 and len(set(map(len,d.values())))==1
 delta=sum(st.mean(v)for v in d.values())
 se=math.sqrt(sum(st.variance(v)/len(v) for v in d.values()))
 vs=sum(d.values(),[])
 return [len(vs),sum(v>1e-7 for v in vs),sum(abs(v)<=1e-7 for v in vs),sum(v< -1e-7 for v in vs),round(delta,6),round(se,6)]
if __name__=='__main__':
 out=Path(__file__).parent
 rows=[("aurora","drift1","longer"),("echo","echo1bench","echo"),("aurora","north1","aurora"),("latitude","north1","lands"),("echo","north1","echo"),("combined","north1","mixed"),("boreal","north1","boreal"),("ridge","ridge1","narrow"),("ridge","tide1","ridge"),("current","current1","current"),("current","tide1","current"),("current","pool1","current"),("aurora","star1","aurora"),("aurora","ridge1","aurora")]
 with (out/'comparisons.csv').open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow(['version','trial','arm','cases','wins','ties','losses','per25_delta_vs_average_summit','paired_standard_error_per25'])
  seen=defaultdict(list)
  for version,tag,k in rows:
   if not Path('bin/stride/'+tag+'/scores.csv').exists():continue
   try:vals=evaluate([(tag,k)])
   except (AssertionError,KeyError):continue
   seen[version].append((tag,k))
   w.writerow([version,tag,k,*vals])
   (out/(tag+'.csv')).write_bytes(Path('bin/stride/'+tag+'/scores.csv').read_bytes())
  for v,keys in seen.items():
   if len(keys)>1:w.writerow([v,'all','',*evaluate(keys)])
