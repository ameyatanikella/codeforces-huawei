"""An independent comparison with the count-matched runs."""
from scale_tools import *
from scale_check import store,write_table
extra=dict(zip(['yoke3ab','yoke129ab','terrace257ab','gyrfalcon'],prospects))
trainnames=names[22:90]
more=names[90:117]
def get(plus=True):
 x=defaultdict(dict)
 budgets={};pools=names[22:63]
 expected=trainnames+(more+list(extra)if plus else [])
 for flag in 'LM':
  for pre in ['equal','equalNext']+(['stepHold'] if plus else []):
   tag=pre+flag
   for r in csv.DictReader(open(d/(tag+'.csv'))):
    c=flag,r['case']
    assert budgets.setdefault(c,r['budget'])==r['budget']
    if not r['name'].startswith('equal_'):continue
    k=r['name'][6:]
    if k not in expected or pre=='stepHold'and k in trainnames:continue
    assert k not in x[c] and float(r['points'])>0
    x[c][k]=float(r['points'])
 assert len(x)==50 and all(set(g)==set(expected)for g in x.values())
 X={}
 for n in expected:
  a=[];z=[];m=[]
  for g in x.values():
   pool=[g[k]for k in pools];v=g[n];f=st.mean(pool)
   a.append(st.mean(float(v>s)+.5*(v==s)for s in pool))
   z.append((v-f)/(.005+st.stdev(pool)))
   m.append(25*(v-f))
  X[n]=dict(case_rank=st.mean(a),case_z=st.mean(z),raw=st.mean(m))
 return X
def fit():
 X=get(False);y=labels(90)
 obj={a:train(X,y,trainnames,a)for a in ('mean','case_rank','case_z','raw')}
 store('steps_fixed.json',obj)
 print('Fixed rank map and checks on',len(trainnames),'previous releases.')
def test():
 o=json.loads((d/'steps_fixed.json').read_text());X=get()
 y=labels(117)
 table={k:{p:predict(X[p],model)for p in more+list(extra)} for k,model in o.items()}
 def metric(k,q):return rank_metrics([table[k][n] for n in q],[y[n]for n in q])
 data={}
 for k in table:
  data[k]=metric(k,more)
  print(k,*('%+.3f'%v for v in data[k].values()))
 other=json.loads((d/'scale95_frozen.json').read_text())
 m=other['predictions'][other['rule']]
 table['combined']={n:.5*(table['case_rank'][n]+m[extra.get(n,n)]) for n in end+list(extra)}
 data['combined']=metric('combined',end)
 print('combined',*('%+.3f'%v for v in data['combined'].values()))
 store('steps_holdout.json',dict(metrics=data,pred=table))
 write_table('steps_test.csv',[dict(program=n,actual=y.get(n,''),**{a:t.get(n,'')for a,t in table.items()})for n in more+list(extra)])
if __name__=='__main__':
 if sys.argv[1]=='fit':fit()
 if sys.argv[1]=='test':test()
