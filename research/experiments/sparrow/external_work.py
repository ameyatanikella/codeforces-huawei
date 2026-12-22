from external_replay import *
from forecast_next import gather_steps,panels
from isowork import isolate
from workshop import save
import ast
sys.path.insert(0,'research/experiments/v36')
from packseq import tokens
def lex(p):
 s=sp.check_output(['g++-16','-std=c++23','-E','-P',p]).decode()
 return tokens(s[s.index('struct RNG'):])
def check(n,row):
 sol=Path('research/sources/former_names','solver_'+n+'.cpp')
 v=Path('versions/compact',n+'.cpp')
 x=lex(sol);y=lex(v)
 assert len(x)==len(y),(n,len(x),len(y))
 path=Path('bin','apex915'if n.startswith('apex')else row['family'],n+'_min.map')
 if path.exists():
  mapping=ast.literal_eval(path.read_text())
  back={v:k for k,v in mapping.items()}
  assert list(x)==[back.get(t,t)for t in y],n
 else:
  # A missing map can be checked with a bijective identifier relabeling.
  mapping=dict(zip(x,y));rev=dict(zip(y,x))
  assert len(mapping)==len(rev)and all(mapping[t]==u and rev[u]==t for t,u in zip(x,y))
  assert all(t==u or (t.isidentifier()and u.isidentifier())for t,u in mapping.items())
 return len(x)
def build(h):
 jobs=[];tot=0
 for n,row in h.items():
  tot+=check(n,row)
  k='equal_'+n
  z=isolate(n);assert z.count('iters>=localSteps')==1
  save(k,z)
  if not (b/k).exists()or(b/k).stat().st_mtime<(b/(k+'.cpp')).stat().st_mtime:jobs.append(k)
 print('Reconstructed',len(h),'solvers with',tot,'matching source tokens after preprocessing.',flush=True)
 for j in range(0,len(jobs),7):
  sp.run(['bash',d/'compile.sh',*jobs[j:j+7]],check=True)
  print('Compiled',min(j+7,len(jobs)),'of',len(jobs),flush=True)
root='externalStep'
def replay(h):
 for f,folder,seed in panels:
  os.environ['EQUAL_PLAN']='equal'+f
  trial(root+f,folder,2,['equal_'+n for n in list(h)+['dunlin','kagu']],1.89,seed)
def forecasts(h):
 x=gather_steps(list(h),root)
 timed=json.load(open(d/'external_forecasts.json'))
 model=json.load(open(d/'steps_fixed.json'))['case_rank']
 q={}
 for n in h:
  est=predict(x[n],model)
  q[n]=dict(timed[n],fixed=est,mix=.5*(timed[n]['progress']+est))
 store('external_work_forecasts.json',q)
def evaluate(h):
 q=json.load(open(d/'external_work_forecasts.json'))
 rows=[dict(program=n,submission=v['id'],series=v['family'],actual=float(v['display']),**q[n])for n,v in h.items()]
 data=[]
 for grp,r in [('all',rows),('meridian',[u for u in rows if u['series']=='meridian'])]:
  print('Subset',grp,len(r),'MAE bias RMSE r rho pairs wide top-half top-quarter gain')
  for key in sorted(next(iter(q.values()))):
   mm=rank_metrics([u[key]for u in r],[u['actual']for u in r])
   data.append(dict(series=grp,method=key,**mm))
   print(key,*('%+.3f'%v for v in mm.values()))
 write_table('external_work_test.csv',rows);write_table('external_work_metrics.csv',data)
if __name__=='__main__':
 h=entries();cmd=sys.argv[1]
 if cmd=='build':build(h)
 if cmd=='run':replay(h)
 if cmd in ('run','test'):forecasts(h);evaluate(h)
