"""Fit models of success and duration on randomized repair data, with entire held-out instances."""
import os,sys
from pathlib import Path
import numpy as np
from bench import *
keys='frac depth temp pressure room rebate dg de cost budget win prior old1 old2 old3 low mid peak wh len dist free dir edge rev open trustz trusty trustx trustq wid neighbors tax scale N debt surplus score paid delta usec'.split()
assert len(keys)==41
def read(train):
 arr=[]
 for p in sorted((B/'learn').glob('*.bin')):
  k=p.stem.split('-p')[-1]
  if (int(k[:2])<=17)!=train:continue
  a=np.fromfile(p,'f').reshape(-1,len(keys))
  if len(a):arr.append(a)
 return np.concatenate(arr,axis=0).T
def transform(x,stage,full):
 v={k:x[i].astype('d')for i,k in enumerate(keys)}
 r=v['surplus']
 which=(v['depth']==0) if stage==0 else (v['depth']>0)
 which&=(v['win']<10)&(v['room']>-4)
 data={}
 def add(k,v):data[k]=v[which]
 add('bias',np.ones(len(r)))
 for k in 'frac temp cost rebate mid low peak old3'.split():add(k,np.clip(v[k],-2.,2.))
 for k in 'score surplus'.split():
  add(k,np.clip(v[k],-2.,2.))
  add(k+'+',np.maximum(v[k],0.))
 add('small',np.minimum(.45,v['peak']))
 add('mid+',np.maximum(0.,v['mid']))
 add('old2',v['old2']);add('edge',v['edge'])
 if full:
  for k in 'win prior old1 open free dir trustq dg de'.split():add(k,np.clip(v[k],-2.,2.))
  add('depth',v['depth']/4)
  add('short',np.minimum(v['len'],7)/7)
  add('near',np.minimum(v['dist'],10)/10)
  add('dist',np.minimum(v['dist'],140)/140)
  add('gap',np.clip((v['dist']-2)*v['mid']/50,-1,1))
  add('wid',np.minimum(100.,v['wid'])/100)
  add('neighbors',np.minimum(6.,v['neighbors'])/6)
  add('tax',np.clip(v['tax'],0,1))
  add('scale',np.minimum(.007,v['scale'])*500)
  add('debt',v['debt']>0)
  add('pressure',np.minimum(v['pressure'],1.))
  add('shortfall',np.minimum(0.,v['cost']))
  add('budget',v['budget']<2.)
  add('t',v['temp']*np.clip(v['peak'],-1.,1.))
  add('above',np.clip(v['mid']+v['low'],0.,1.))
  add('bound',np.maximum(0.,v['temp']+np.clip(r,-3,1)))
 return list(data),np.stack(list(data.values()),axis=1),{k:d[which]for k,d in v.items()}
def train0(x,y,reg=4):
 if len(x)>160000:
  choose=np.random.default_rng(13).choice(len(x),size=160000,replace=False)
  x=x[choose];y=y[choose]
 b=np.zeros(x.shape[1])
 ident=reg*np.eye(len(b))
 for _ in range(12):
  a=np.clip(x@b,-30,30);p=1/(1+np.exp(-a))
  grad=x.T@(y-p)-reg*b
  h=(x.T*(p*(1-p)))@x+ident
  d=np.linalg.solve(h,grad)
  b+=d*min(1,3/np.max(np.abs(d)))
  if np.max(np.abs(d))<1e-5:break
 return b
def metrics(name,c,y):
 a=np.argsort(-c);p=y['paid'][a];t=y['usec'][a];d=y['delta'][a]
 print(name,'by share retained 10-25-50-75% then all, success coverage / time / gain',*['%.2f/%.2f/%.2f'%(p[:k].sum()/p.sum(),t[:k].sum()/t.sum(),d[:k].sum()/max(1e-9,d.sum()))for k in (len(c)//10,len(c)//4,len(c)//2,len(c)*3//4,len(c))])
def run(train,test,stage):
 for full in [False,True]:
  keys,tr,q=transform(train,stage,full)
  _,ev,v=transform(test,stage,full)
  print('depth',stage,'wide',full,len(tr),len(ev),'paid %.3f delta %.4f us %.2f'%(v['paid'].mean(),v['delta'].mean(),v['usec'].mean()))
  if not full:metrics('old',v['score'],v)
  b=train0(tr,q['paid']);a=ev@b
  print(' '.join('%s=%.3f'%p for p in zip(keys,b)))
  metrics('fit',a,v)
  # Expected cost on the same scale. Wins closing immediately may be cheaper.
  y=np.log(1+.9*np.minimum(30,q['usec']))
  u=np.linalg.solve(tr.T@tr+2*np.eye(len(b)),tr.T@y)
  print('time',' '.join('%s=%.3f'%p for p in zip(keys,u)))
  metrics('net',np.logaddexp(-a,0)*-1.-ev@u,v)
if __name__=='__main__':
 train,test=read(True),read(False)
 print('shapes',train.shape,test.shape)
 for stage in (0,1):run(train,test,stage)
