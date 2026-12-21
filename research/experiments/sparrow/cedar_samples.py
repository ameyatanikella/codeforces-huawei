"""Generate features once, prior to fitting the arc model."""
import csv,os,subprocess,concurrent.futures as cf
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
panels=list(zip('CLBXIH','canyon lagoon broad mixed indigo heath'.split()))
def sample(job):
 part,tag,path,index=job
 base=b/'cedardata'/(tag+'_'+path.stem)
 pairs=sorted((b/('gradient'+tag)).glob(path.stem+'_*.out'))
 assert len(pairs)==54,(tag,path,len(pairs))
 y=base.with_suffix('.txt')
 samples=base.with_suffix('.bin')
 if not samples.exists():
  tmp=base.with_suffix('.tmp')
  env=dict(os.environ,ROUTE_RNG=str(117285267+index*78389),CEDAR=str(tmp),ROUTE_TL='1.88')
  with path.open()as f:subprocess.run([b/'cedar_train'],stdin=f,env=env,stdout=subprocess.DEVNULL,check=True,timeout=5)
  assert tmp.stat().st_size>8
  tmp.rename(samples)
 if not y.exists():
  y.write_text(str(len(pairs))+'\n'+'\n'.join(p.read_text().strip()for p in pairs)+'\n')
 return f'{part} {samples} {y}'
def main():
 jobs=[]
 (b/'cedardata').mkdir(exist_ok=True)
 for k,(tag,folder) in enumerate(panels):
  vals=list(csv.DictReader((d/('gradient'+tag+'.csv')).open()))
  assert len(vals)==1350 and min(float(r['points'])for r in vals)>0
  for c in sorted({x['case']for x in vals}):
   jobs.append((int(k>=3),tag,b/folder/(c+'.in'),len(jobs)))
 assert len(jobs)==150
 with cf.ThreadPoolExecutor(7)as pool:rows=list(pool.map(sample,jobs))
 (b/'cedar_list.txt').write_text('\n'.join(rows)+'\n')
 print('Prepared',len(rows),'independent early searches')
if __name__=='__main__':main()
