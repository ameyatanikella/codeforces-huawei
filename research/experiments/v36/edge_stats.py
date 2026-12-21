import subprocess,statistics as st,collections as co,os,sys,concurrent.futures as cf,csv
from pathlib import Path
root=Path(os.environ['D'])
def one(p):
 files=sorted((root/'seeds').glob(p.stem+'_v27b*.out'))
 r=subprocess.check_output([root/'edge']+files,stdin=p.open('rb'),text=True)
 (root/'links'/(p.stem+'.txt')).write_text(r)
 a=[list(map(float,t.split()))for t in r.splitlines()]
 freq=co.Counter((v[2],v[3])for v in a)
 vals=[]
 for x in [a,[v for v in a if freq[v[2],v[3]]<7]]:
  if not x:continue
  vv=[[u[7],u[8],u[9],u[10],u[13],u[15],min(u[16:]),u[9]>24 and u[10]>5,min(u[9],u[10])>5,min(u[9],u[10])>5 and min(u[11],u[12])<=3,min(u[16:])==0]for u in x]
  vals.append([len(x)/8,*[st.median(e) if i<7 else st.mean(e) for i,e in enumerate(zip(*vv))]])
 return p.stem,vals
(root/'links').mkdir(exist_ok=True)
with cf.ThreadPoolExecutor(6)as pool,open('edges.csv','w')as f:
 out=csv.writer(f)
 print('dynamic links: # raw within pref inc #avail credit slack missed beyondTop5 nearTop3 atLimit')
 for name,vals in pool.map(one,sorted((root/'study0').glob('*.in'))):
  out.writerow([name,*sum(vals,[])])
  if len(vals)>1:print(name[7:9],*[round(x,2) for x in vals[-1]])
