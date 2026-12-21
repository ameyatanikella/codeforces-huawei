"""Only compare at the anneal boundary. Extra work in the final polish
and in individual operators is outside the proposal count."""
from progress_results import *
def compare(suffixes):
 old=collect(['observe'+u for u in suffixes])
 new=collect(['equal'+u for u in suffixes],'equal_')
 order=order0(); keys=list(order)[:63]; outcome=[order[k]for k in keys]
 assert len(keys)==63
 paired=[]
 for u in suffixes:
  a=old['observe'+u];b=new['equal'+u]
  assert set(a)==set(b)
  for c in a:
   assert set(a[c])==set(b[c])==set(keys)
   paired.append((a[c],b[c]))
 print(len(keys),'versions',len(paired),'matched inputs',len(keys)*len(paired),'fixed targets reached')
 def col(k,s):
  return [st.mean(x[k][s]for x in r)for r in paired]
 vals={};rep={}
 for name,s,i in [('time','walk',0),('equal','walk',1),('work','steps',0),('polished','finish',0),('equalUpdates','updates',1),('equalChanges','changed',1),('equalValid','valid',1)]:
  cells=[list(t[i][k][s]for t in paired) for k in keys]
  vals[name]=[st.mean(x)for x in cells]
  rep[name]=[[st.mean(x[i:i+25])for x in cells]for i in range(0,len(paired),25)]
 for tab in [vals]+[ {k:v[i]for k,v in rep.items()}for i in range(len(suffixes)) ]:
  v=[a-b for a,b in zip(tab['equal'],tab['time'])]
  if tab is vals:tab['equalGain']=v
  else:rep.setdefault('equalGain',[]).append(v)
 with (d/('equal'+str(len(paired))+'.csv')).open('w')as f:
  w=csv.writer(f);w.writerow(['name','official']+list(vals))
  for j,k in enumerate(keys):w.writerow([k,outcome[j]]+[v[j]for v in vals.values()])
 print('metric           n    r     rho    r|work   panels       pair wins   omit one')
 for a,b in [(0,22),(22,51),(51,63),(22,63)]:
  y=outcome[a:b];t=vals['work'][a:b]
  for m,z in vals.items():
   x=z[a:b]
   r,rho,_,lo,hi,pairs,p=corrs(x,y)
   part=corr(adjust(x,t),adjust(y,t)) if m!='work' else 0
   panels=' '.join('%+.3f'%corr(v[a:b],y) for v in rep[m])
   print('%-15s %2d %+.3f %+.3f %+.3f  %-13s %8s    %+.3f to %+.3f'%(m,b-a,r,rho,part,panels,pairs,lo,hi))
  print('time vs equal',round(corr(vals['time'][a:b],vals['equal'][a:b]),3),'work vs change',round(corr(t,vals['equalGain'][a:b]),3))
if __name__=='__main__':compare(sys.argv[1:]or['L','M'])
