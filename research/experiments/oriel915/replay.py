from build import *
from bench import suite
import csv,random,statistics as st,math,collections
from concurrent.futures import ThreadPoolExecutor,as_completed
def compile_replay(extra='',code=None,name='replay',base=None):
 z=one(base or read('kagu'),'int main(){',inc('cross')+'\n'+extra+'\nint main(){')
 z=one(z,' vector<pair<string,vector<int>>>seeds;', (code or inc('replay'))+'\n vector<pair<string,vector<int>>>seeds;')
 build(name,z)
def report(rows,details=False):
 by=collections.defaultdict(list)
 for r in rows:
  by[r['arm']].append(r)
  if details:by[r['case'].partition('/')[0]+' '+r['arm']].append(r)
 print('arm count   +/25 SE   gain%   mean-ms   calls    successful   maxΔ')
 for arm,t in sorted(by.items()):
  v=list(map(lambda r:float(r['gain']),t))
  print(f'{arm:32} {len(v):3} {25*st.mean(v):+.3f} {25*st.stdev(v)/math.sqrt(len(v)) if len(v)>1 else 0:.3f} {100*sum(x>1e-8 for x in v)/len(v):.1f} {st.mean(float(r["time"]) for r in t)*1e3:.1f} {st.mean(int(r["calls"]) for r in t):.1f} {st.mean(int(r["wins"]) for r in t):.1f} {max(v):.3f}')
def job(q):
 k,p,arm=q
 exe,_,codes=arm.partition(':');mode,*extra=codes.split('+')
 key=k.replace('/','-')
 env=dict(os.environ,MODE=mode,ROUTE_TL=tl,START=str(B/source/(key+'_record.out.log')),FINAL=str(B/source/(key+'_record.out')))
 for e in extra:
  a,v=e.split('=');env[a]=v
 if env.get('OTHER'):env['ALT']=str(B/'intro'/(key+'_'+env['OTHER']+'.out'))
 out=B/tag/(key+'_'+arm+'.out')
 with p.open()as f,out.open('w') as o:
  pr=sp.run([B/exe],env=env,stdin=f,stdout=o,stderr=sp.PIPE,timeout=20+float(tl))
 if pr.returncode:raise ValueError((k,arm,pr.returncode,pr.stderr[:300]))
 vals=pr.stderr.decode().strip().splitlines()[-1].split()
 _,calls,wins,count,t,dl,b=vals
 actual=sp.run([B/'scorer',p,out],capture_output=True,text=True)
 if actual.returncode:raise ValueError((k,arm,actual.stdout))
 score=float(actual.stdout.split()[-1])
 if abs(score-float(b)*math.exp(float(dl)))>1e-6:raise ValueError((k,arm,score,vals))
 return [k,arm,calls,wins,count,t,b,score,score-float(b)]
if __name__=='__main__':
 if sys.argv[1]=='build':compile_replay();sys.exit()
 if sys.argv[1]=='report':report(list(csv.DictReader((D/(sys.argv[2]+'.csv')).open())),len(sys.argv)>3);sys.exit()
 tag,spec,tl,*arms=sys.argv[1:];source=os.getenv('SRC','sample')
 jobs=[(k,p,a)for k,p in suite(spec) if int(p.stem.split('N')[1])>=50 for a in arms]
 (B/tag).mkdir(exist_ok=True);random.Random(23541).shuffle(jobs)
 path=D/(tag+'.csv')
 if path.exists():
  have={(r['case'],r['arm'])for r in csv.DictReader(path.open())};jobs=[r for r in jobs if (r[0],r[2])not in have]
 print(tag,len(jobs),'jobs',flush=True)
 with path.open('a')as f,ThreadPoolExecutor(min(9,int(os.getenv('WORK','7'))))as pool:
  w=csv.writer(f)
  if f.tell()==0:w.writerow('case arm calls wins count time start end gain'.split())
  for z in as_completed([pool.submit(job,j)for j in jobs]):w.writerow(z.result());f.flush()
 report(list(csv.DictReader(path.open())))
