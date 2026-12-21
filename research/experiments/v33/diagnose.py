import subprocess,os,csv,math,statistics as st,concurrent.futures as cf
from pathlib import Path
b=Path('/tmp/ic33')
def run(p):
 with p.open('rb')as f:
  q=subprocess.run([b/'diag'],stdin=f,capture_output=True,env=dict(os.environ,ROUTE_TL='1.8'),check=True)
 out=b/(p.stem+'.out');out.write_bytes(q.stdout)
 score=subprocess.check_output([b/'score',p,out],text=True)
 assert 'valid: yes'in score
 return [[p.stem,*l.split()]for l in q.stderr.decode().splitlines()]
if __name__=='__main__':
 with cf.ThreadPoolExecutor(7)as pool:rows=sum(pool.map(run,sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in'))),[])
 with open('diag.csv','w')as f:
  w=csv.writer(f);w.writerow('file tranche iter attempts recursions chainSuccess blocked candidates windows accepted feasible violations samples best current G cost E invT'.split());w.writerows(rows)
