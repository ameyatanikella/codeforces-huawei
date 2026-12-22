"""Describe a practical selection problem on the 24-release test.
Do not use this comparison to refit either rule. Four consecutive
solvers are treated as options available in one development session."""
from scale_tools import *
from scale_check import write_table
import random,itertools
def evaluate(p,t):
 # Use unordered pairs where both forecasts and scores are available.
 pairs=[(t[a]-t[b],p[a]-p[b])for a,b in itertools.combinations(range(len(t)),2)if t[a]!=t[b]]
 def success(z):
  x=[float(u*v>0)+.5*float(v==0)for u,v in z]
  return (len(x),st.mean(x)if x else .5)
 close=success([(u,v)for u,v in pairs if abs(u)<=.15])
 large=success([(u,v)for u,v in pairs if abs(u)>.15])
 gains=[];top=[];worst=[];ceil=[]
 for i in range(0,len(p),4):
  y=t[i:i+4];x=p[i:i+4]
  chosen=[a for a,b in zip(y,x)if b==max(x)]
  gains.append(st.mean(chosen)-st.mean(y));ceil.append(max(y)-st.mean(y))
  top.append(chosen.count(max(y))/len(chosen));worst.append(chosen.count(min(y))/len(chosen))
 return dict(close=close[1],large=large[1],n_close=close[0],n_large=large[0],top=sum(top),bottom=sum(worst),quartet_gain=st.mean(gains),perfect_gain=st.mean(ceil))
def run(*args):
 x=json.load(open(d/'scale95_frozen.json'));parse=x['predictions']
 methods=dict(raw=parse['raw_on_record'],timed=parse[x['rule']])
 if 'steps'in args:
  a=json.load(open(d/'steps_holdout.json'))['pred']
  methods.update(fixed=a['case_rank'],mix=a['combined'])
 y=labels(117);rows=[]
 for k,r in methods.items():
  p=[r[n]for n in end];t=[y[n]for n in end]
  vals=evaluate(p,t)
  print(k,' '.join('%s=%.3f'%(n,q)for n,q in vals.items()))
  rows.append(dict(method=k,**vals))
 if 'steps'in args:write_table('cf_choices.csv',rows)
if __name__=='__main__':run(*sys.argv[1:])
