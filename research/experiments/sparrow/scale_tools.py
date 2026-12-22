"""Same-input comparison. Columns and fitted values use development
programs only, even when the replay includes later programs."""
import json,hashlib,math,statistics as st,csv,sys
from collections import defaultdict,Counter
from pathlib import Path
from carryover import measures,ranks
from duels import read,matchup,tally
from transfer95 import d,b,names,first,last,anchors,blocks,prospects,key
dev=[n for n in names[22:66]if n not in anchors]
val=[n for n in names[66:93]if n not in anchors]
end=names[93:117]
assert (len(dev),len(val),len(end))==(43,26,24)
def labels(stop):
 return {a[1]:float(a[2])for row in (d/'runs.tsv').read_text().splitlines()[:stop] if (a:=row.split())}
def source(n):
 return n+'_min' if n in names else n
def inputs(k=5):
 x=read([key(i)for i in range(k)])
 assert len(x)==5*k
 manifest={q['id']:q for q in json.load(open(b/'bayfield/manifest.json'))['cases']if q['sibling']==0}
 assert len({u for tag,u in x})==len(x)
 for (tag,p),r in x.items():
  assert int(p[1:3])in map(int,blocks[int(tag[-1])].split(','))
  assert int(next(iter(r.values()))['budget'])==manifest[p]['budget']
  assert len(r)==104 and not set(map(source,dev+val+end))-set(r)
 return x,manifest
def contrib(a,b):
 s=float(a['points']);h=float(b['points']);j=s-h
 weight=j/math.log1p(j/h)if j else h
 charge=weight*(int(b['cost'])-int(a['cost']))/int(a['budget'])
 risk=.002*weight*(float(b['risk'])-float(a['risk']))
 return charge,risk,j-charge-risk
def variables(x,metadata,programs,fit):
 # Include no feature derived from a judge case identity or result.
 reference=['dunlin_min','dunlin_min:r','kagu_min','kagu_min:r']
 out={}
 for n in programs:
  a=defaultdict(list)
  for (tag,p),row in x.items():
   r=row[source(n)]
   c=float(r['points']);refs=[row[k]for k in reference]
   s=[float(r0['points'])for r0 in refs]
   m=st.mean(s);diff=c-m
   slot=metadata[p];lo=slot['arcs']/slot['n']<1.05 and slot['mean_span']/slot['n']>.21
   basis=[float(row[source(k)]['points'])for k in fit]
   mu=st.mean(basis);sigma=st.stdev(basis)
   fee,risk,quality=map(st.mean,zip(*(contrib(r,ref)for ref in refs)))
   y=[c-z for z in s]
   recent=st.mean(float(row[z]['points'])for z in ['v38_original','v38_original:r'])
   v=dict(raw=25*diff,dunlin=25*st.mean(y[:2]),kagu=25*st.mean(y[2:]),relative=10000*math.log(c/m),
    wins=st.mean(.5 if abs(t)<1.e-9 else float(t>0)for t in y),
    sweep=1 if min(y)>1.e-9 else -1 if max(y)<-1.e-9 else 0,
    case_rank=st.mean(1 if c>h+1.e-9 else 0 if c<h-1.e-9 else .5 for h in basis),
    case_z=(c-mu)/(sigma+.005),scaled=diff/(.005+st.stdev(s)),
    cap=25*min(.04,max(-.04,diff)),strong=25*min(.02,max(-.02,diff)),
    progress=25*diff*min(3.,max(.1,(m-recent)/.055)),
    floor=25*min(0,diff),up=25*max(0,diff),fee=25*fee,risk=25*risk,quality=25*quality,
    open=25*diff*lo,constrained=25*diff*(not lo))
   assert abs(v['fee']+v['risk']+v['quality']-v['raw'])<1.e-8
   for k,t in v.items():a[k].append(t)
  q={k:st.mean(z)for k,z in a.items()};j=max(1,len(x)//10)
  q.update(trim=st.mean(sorted(a['raw'])[j:-j]),median=st.median(a['raw']),se=st.stdev(a['raw'])/len(x)**.5)
  out[n]=q
 return out
def gauss(mat,rhs):
 m=[r[:]+[v]for r,v in zip(mat,rhs)]
 n=len(m)
 for j in range(n):
  p=max(range(j,n),key=lambda i:abs(m[i][j]))
  m[p],m[j]=m[j],m[p]
  t=m[j][j];assert abs(t)>1.e-12
  m[j]=[q/t for q in m[j]]
  for k in range(n):
   if k==j:continue
   t=m[k][j];m[k]=[u-t*v for u,v in zip(m[k],m[j])]
 return [row[-1]for row in m]
singles='raw relative wins case_rank case_z scaled trim cap strong median sweep progress'.split()
models={
 'mean':[], 'raw_on_record':[],**{k:[k]for k in singles},
 'constraints':['open','constrained'],
 'components':['fee','risk','quality'],
 'balance':['floor','up'],
 'stable':['wins','raw','case_z','trim','relative','sweep'],
 'joint':['case_rank','case_z','raw','fee','quality','wins','trim','open','constrained','floor','up','progress']}
def train(X,ys,fit,label):
 if label=='raw_on_record':return {'constant':ys['dunlin'],'coef':{'dunlin':1.}}
 mu=st.mean(ys[n]for n in fit)
 if label=='mean':return {'constant':mu,'coef':{}}
 cols=models[label]
 z={k:st.mean(X[i][k]for i in fit)for k in cols}
 s={k:max(1.e-10,st.stdev(X[i][k]for i in fit))for k in cols}
 rows=[[(X[i][k]-z[k])/s[k]for i in fit]for k in cols]
 def dot(a,b):return sum(q*w for q,w in zip(a,b))
 penalty=.00001 if len(cols)==1 else .5*len(fit)
 A=[[dot(a,b)+(penalty if i==j else 0.)for j,b in enumerate(rows)]for i,a in enumerate(rows)]
 B=[dot(a,[ys[w]-mu for w in fit])for a in rows]
 beta={k:t/s[k]for k,t in zip(cols,gauss(A,B))}
 if len(cols)==1:beta={k:max(t,0.)for k,t in beta.items()}
 return dict(constant=mu-sum(z[k]*beta[k]for k in beta),coef=beta)
def predict(z,model):
 return model['constant']+sum(z[k]*a for k,a in model['coef'].items())
def rank_metrics(pred,actual):
 m,b0,e,r0,r1,c=measures(pred,actual)
 n=len(pred);j=(n+3)//4
 pairs=[(u-v)*(x-y)for i,(u,x)in enumerate(zip(pred,actual))for v,y in zip(pred[:i],actual[:i])if abs(x-y)>=.25]
 w=st.mean(.5 if v==0 else float(v>0)for v in pairs)if pairs else .5
 cut=sorted(pred)[-j]
 good=[x for u,x in zip(pred,actual)if u>cut]
 ties=[x for u,x in zip(pred,actual)if u==cut]
 lift=(sum(good)+(j-len(good))*st.mean(ties))/j-st.mean(actual)
 sub=sorted(zip(actual,pred),reverse=True)[:(n+1)//2]
 aa,pp=zip(*sub)
 top=measures(pp,aa)[-1]
 return dict(mae=m,bias=b0,rmse=e,r=r0,rho=r1,pairs=c,wide=w,tophalf=top,top25_gain=lift)
def run(x,meta,fit,test,y,show=True):
 X=variables(x,meta,fit+test,fit)
 forecasts={};out={}
 for label in models:
  trained=train(X,y,fit,label)
  p=[predict(X[n],trained)for n in test]
  forecasts[label]=p
  stats=rank_metrics(p,[y[n]for n in test])
  out[label]=stats
 if show:
  print('MAE bias RMSE Pearson Spearman pairs wide top-half top-quarter gain')
  for k in out:print('%16s'%k,*('%+.3f'%v for v in out[k].values()))
 return out,forecasts,X
