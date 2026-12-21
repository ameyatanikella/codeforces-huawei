import sys,csv,math,subprocess,os,statistics as st
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
tag=sys.argv[1]
d=Path(__file__).parent;b=Path('bin/stride')
dest=b/(tag+'_replay');dest.mkdir()
def run(row):
 f=row['case'];k=row['seed']
 inp=b/'coast50'/(f+'.in')
 name=f+'_'+k+'_tempo.out'
 out=dest/name
 with inp.open()as data,out.open('w')as ordered:
  a=subprocess.run([b/tag],stdin=data,stdout=ordered,env=dict(os.environ,ROUTE_RNG=k,ORDER=str(b/'land_A'/name)),capture_output=False,stderr=subprocess.PIPE,check=True)
 vals=a.stderr.decode().split()
 used,gain=map(float,vals[:2])
 chk=subprocess.check_output([b/'score',inp,out],text=True)
 assert chk.startswith('valid: yes')
 delta=float(chk.split()[-1])-float(row['points'])
 assert delta>=-1e-8 and abs(math.expm1(gain)*float(row['points'])-delta)<1e-6
 return [f,k,used,delta]+vals[2:]
if __name__=='__main__':
 with ThreadPoolExecutor(5)as pool:
  t=list(pool.map(run,[r for r in csv.DictReader((d/'land_A.csv').open())if r['arm']=='tempo']))
 with (d/(tag+'_replay.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['case','seed','cpu','delta']+list(range(len(t[0])-4)));w.writerows(t)
 assert len(t)==200
 print('gains',sum(v[3]>1e-8 for v in t),'mean25',25*st.mean(v[3]for v in t),'ms avg/max',1000*st.mean(v[2]for v in t),max(v[2]for v in t)*1000)
 print('seed gains',*[round(25*st.mean(v[3]for v in t if v[1]==k),5)for k in sorted(set(v[1]for v in t))])
 print('max',sorted(t,key=lambda r:-r[3])[:3])
