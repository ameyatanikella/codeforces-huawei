"""Is an apparent association driven by one variant? Is it stable on
new local data, and does it persist after centering in each generation?"""
from predict import *
from progress_results import collect
metrics=['steps','accepted','changed','persistence','improvements','temperature','early','second_half','polish','finish','last','valid','deficit','active','updates','start_gain','post_start','endgame']
def study():
 h=collect(['observeL','observeM'])
 a=order0();label=list(a)[:63]
 y=[a[k]for k in label]
 def remove(v,h):return v[:h]+v[h+1:]
 desc=[]
 for i,key in enumerate(metrics):
  q,r=[[st.mean(row[s][key]for row in tab.values()) for s in label]for tab in h.values()]
  x=[(u+v)*.5 for u,v in zip(q,r)]
  vals=[]
  for l,t in [(0,22),(22,51),(51,63),(22,63)]:
   p=x[l:t];j=y[l:t]
   loo=[corr(remove(p,i),remove(j,i))for i in range(len(p))]
   v=[corr(s[l:t],j)for s in [q,r]]
   vals.append(dict(r=corr(p,j),rho=corr(ranks(p),ranks(j)),reliable=corr(q[l:t],r[l:t]),lo=min(loo),hi=max(loo),panels=v))
  desc.append(dict(metric=key,groups=vals))
 best=max(desc[:9],key=lambda d:abs(d['groups'][0]['r']))
 print('first 22 choice',best['metric'])
 print('               r early    r 29    r 12    r 41   rho 41   local r 41   omit one range     panels')
 for c in desc:
  u,v,w,t=c['groups']
  print('%-14s %+.3f   %+.3f  %+.3f  %+.3f  %+.3f    %+.3f   %+.3f to %+.3f   %+.3f %+.3f'%(c['metric'],u['r'],v['r'],w['r'],t['r'],t['rho'],t['reliable'],t['lo'],t['hi'],*t['panels']))
 import json
 (d/'progress_stability.json').write_text(json.dumps(desc,indent=1)+'\n')
if __name__=='__main__':study()
