"""Diagnose the extra value of fragmented crossover with an oracle pool.
First compare to the best of all full routes. No case-specific choices."""
from pathlib import Path
import os,sys,csv,subprocess as sp,collections,statistics as st,random,concurrent.futures as cf
d=Path(__file__).parent;b=Path('bin/sparrow')
def run(tag,group,ref,modes):
 table=collections.defaultdict(list)
 for r in csv.DictReader((d/(ref+'.csv')).open()):
  if float(r['points'])>0:table[r['case']].append((float(r['points']),r['name']))
 z=b/tag;z.mkdir(exist_ok=True);pool={}
 for c,v in table.items():
  v.sort(reverse=True)
  start=str(b/ref/(c+'_'+v[0][1]+'.out'))
  paths=[(b/ref/(c+'_'+n+'.out')).read_text().strip() for _,n in v]
  paths=list(dict.fromkeys(paths))[1:]
  t=z/(c+'.routes');t.write_text(str(len(paths))+'\n'+'\n'.join(paths)+'\n')
  pool[c]=(v[0][0],v[1][0],str(t),start)
 def test(job):
  c,m=job;best,second,l,start=pool[c]
  env=dict(os.environ,START=start,PARENTS=l,MODE=str(m),ROUTE_TL='2.8')
  inp=b/group/(c+'.in');out=z/(c+'_'+str(m)+'.out')
  with inp.open()as f,out.open('w')as o:r=sp.run([b/'ziptest'],env=env,stdin=f,stdout=o,stderr=sp.PIPE,timeout=15)
  v=sp.run(['bin/scorer',inp,out],capture_output=True,text=True)
  if v.returncode or r.returncode:raise RuntimeError((c,m,v.stdout,r.stderr[:600]))
  score=float(v.stdout.split()[-1]);assert score>=best-.00000001
  lines=r.stderr.decode().strip().splitlines()
  return [c,m,best,second,score,25*(score-best),lines[-2].split()[1],*lines[-1].split()[1:]]
 jobs=[(c,m)for c in pool for m in modes];random.Random(357).shuffle(jobs)
 with (d/(tag+'.csv')).open('x')as f,cf.ThreadPoolExecutor(7) as w:
  out=csv.writer(f);out.writerow('case mode parent runner score change seconds calls skips total paths replaced moves verified width wins changed'.split())
  for a in w.map(test,jobs):out.writerow(a);f.flush()
def show(tag):
 g=collections.defaultdict(list)
 for r in csv.DictReader((d/(tag+'.csv')).open()):g[int(r['mode'])].append(r)
 print('variant      N    mean25      SE    max    wins   ms    checks  swaps')
 v=[]
 for m,a in g.items():
  h=[float(x['change'])for x in a];delta=st.mean(h)
  t=st.mean(float(x['seconds']) for x in a)*1000
  tests=sum(int(x['verified'])for x in a)
  alters=st.mean(int(x['changed'])for x in a)
  if len(a)>1:v.append((-delta,'%8d %5d %9.4f %7.4f %6.3f %5d %6.2f %8d %5.1f'%(m,len(a),delta,st.stdev(h)/len(a)**.5,max(h),sum(x>1e-7 for x in h),t,tests,alters)))
 for x,y in sorted(v):print(y)
if __name__=='__main__':
 if len(sys.argv)>2:run(*sys.argv[1:4],[int(i)for i in sys.argv[4:]])
 show(sys.argv[1])
