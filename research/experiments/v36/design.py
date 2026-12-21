from pathlib import Path
import sys,os,random,csv,math,statistics as st
# A randomized response-surface design with antithetic treatment pairs per instance.
name,tl,content,nn,exp=sys.argv[1:]
schema='active memory target final price persist onset warm gate hard pressure pref crossed fan beam live prior gap block glue width degree'.split()
rnd=random.Random(int(exp))
def assignments():
 n=len(schema);code='1'*n
 out=['v20','v27b','fullhist','policy:GRID='+code]
 def point():
  return [rnd.choice([-1,0,0,1])for i in range(n)]
 for j in range(int(nn)):
  v=point()
  while all(x==0 for x in v):v=point()
  for s in [1,-1]:out.append('policy:GRID='+''.join(str(1+x*s)for x in v))
 return out
prog=Path('bench.py').read_text().replace('name,tl,panels,*other=sys.argv[1:]','name,tl,panels,other=name,tl,content,[]').replace('order=arms.copy();','order=assignments();')
exec(prog)
