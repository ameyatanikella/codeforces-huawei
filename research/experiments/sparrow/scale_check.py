"""Select using past outcomes, freeze, score future releases once.
Evaluate predictions for unsubmitted variants without looking up a label."""
from scale_tools import *
import random
def store(filename,payload):
 z=json.dumps(payload,sort_keys=True,indent=2)+'\n'
 path=d/filename
 if path.exists():assert path.read_text()==z
 else:
  with path.open('x')as f:f.write(z)
def write_table(filename,rows):
 import io
 f=io.StringIO();w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
 path=d/filename
 if path.exists():assert path.read_text()==f.getvalue()
 else:
  with path.open('x')as h:h.write(f.getvalue())
def select():
 y=labels(93)
 assert not (set(end)&set(y))
 x,meta=inputs()
 outs,preds,features=run(x,meta,dev,val,y)
 pick=min(outs,key=lambda k:outs[k]['mae'])
 print('Selected on',len(val),'versions',pick)
 # Refit on all earlier versions for the single chronological test.
 pre=dev+val
 X=variables(x,meta,pre+end+prospects,pre)
 fitted={k:train(X,y,pre,k)for k in set([pick,'mean','raw_on_record','raw','case_rank','case_z','wins','components','joint'])}
 probs={k:{n:predict(X[n],m)for n in end+prospects}for k,m in fitted.items()}
 store('scale95_frozen.json',dict(rule=pick,validation=outs,fit=fitted,predictions=probs,order=end))
 write_table('scale95_validation.csv',[dict(name=n,actual=y[n],**{a:b[j]for a,b in preds.items()})for j,n in enumerate(val)])
 write_table('scale95_stats.csv',[dict(name=n,**v)for n,v in X.items()])
def score():
 data=json.loads((d/'scale95_frozen.json').read_text());k=data['rule']
 assert data['order']==end
 y=labels(117);truth=[y[n]for n in end]
 forecasts=data['predictions']
 metrics={}
 for p,table in forecasts.items():
  values=[table[n]for n in end]
  stats=rank_metrics(values,truth);metrics[p]=stats
  print(('* 'if p==k else '  ')+'%-16s'%p,*('%+.3f'%v for v in stats.values()))
 a=forecasts[k]
 # Compare absolute losses at the level of releases, not 25 x releases.
 # The recent programs are not independent. Resample adjacent groups.
 groups=[end[i:i+3]for i in range(0,len(end),3)]
 errors=[abs(a[n]-y[n]) for n in end]
 trials={}
 for policy in ['mean','raw_on_record']:
  rng=random.Random(828295)
  diffs=[st.mean(abs(a[n]-y[n])-abs(forecasts[policy][n]-y[n])for n in g)for g in groups]
  draws=sorted(st.mean(rng.choices(diffs,k=len(diffs)))for t in range(4000))
  trials[policy]=[st.mean(diffs),draws[100],draws[3899]]
  print('MAE change vs '+policy,' '.join('%.4f'%z for z in trials[policy]))
 band=sorted(errors)[min(len(errors)-1,math.ceil((len(errors)+1)*.90)-1)]
 result=dict(rule=k,holdout=metrics,uncertainty=trials,err90=band)
 print('Observed holdout |error| cutoff',round(band,4))
 for q in prospects:print('Forward',q,'%.3f'%a[q])
 print('True mean and sd','%.3f %.3f'%(st.mean(truth),st.stdev(truth)))
 store('scale95_holdout.json',result)
 write_table('scale95_test.csv',[dict(program=n,actual=y[n],prediction=a[n],absolute_error=abs(y[n]-a[n]),historical_mean=forecasts['mean'][n],dunlin_plus_delta=forecasts['raw_on_record'][n])for n in end])
def progress(k=1):
 x,meta=inputs(k)
 print('Matched',len(x),'cases',len(x)*104,'rows; scheduled fit only when all 25 are complete.')
 # Structural checks only. Synthetic label unit tests never read judge targets.
 rng=random.Random(48251)
 y={k:913+rng.random()for k in names}
 out,pred,X=run(x,meta,dev,val,y,False)
 assert len(X)==69 and len(out)==len(models)
 for label in models:assert all(math.isfinite(v)for v in out[label].values())
 print('Passed all',len(models),'prediction-path checks with dummy targets.')
if __name__=='__main__':
 if sys.argv[1]=='select':select()
 elif sys.argv[1]=='test':score()
 elif sys.argv[1]=='validate':progress(int(sys.argv[2]))
