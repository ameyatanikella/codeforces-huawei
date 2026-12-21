import sys,csv,subprocess,json,hashlib,random
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import made,load_config
def write(folder,k,raw,p,kind,label,original=0):
 f=folder/(k+'.in');f.write_text(raw)
 ans=(folder/'proof'/(k+'.out'));ans.write_text(' '.join(str(v+1)for v in p)+'\n')
 a=subprocess.check_output(['bin/stride/score',f,ans],text=True).splitlines()
 assert a[0]=='valid: yes',(k,a[:2])
 n,_,b=map(int,raw.splitlines()[0].split());m=int(raw.splitlines()[3*n+1])
 w.writerow([folder.name,k,kind,label,n,m,original,b,a[1].split()[1],hashlib.sha256(raw.encode()).hexdigest()])
def vary(raw,b):
 _,tail=raw.split('\n',1)
 n,x=raw.split('\n',1)[0].split()[:2]
 return f'{n} {x} {b}\n'+tail
root=Path('bin/stride')
if __name__=='__main__':
 out=Path(__file__).with_name('slices.csv')
 models=load_config()['profiles']
 edge=root/'cliffs';stress=root/'bills'
 for f in edge,stress:(f/'proof').mkdir(exist_ok=True,parents=True)
 with out.open('w',newline='')as fp:
  w=csv.writer(fp);w.writerow('suite case kind location N M control_B B witness_cost SHA256'.split())
  base=dict(models[3]['params'],win=1.,slack=1.3,edges=0,bmode=0)
  ix=0
  for h in (10,15,18,19,49,149):
   for n in (h,h+1):
    ix+=1
    raw,p,c=made(n,935300+h,dict(base,free=1.))
    write(edge,f'e{ix:02}',raw,p,'size',f'{h}/{h+1}')
  n=200
  for h in ['shortlist','band','mobility','active']:
   for side in (0,1):
    ix+=1
    m={'shortlist':n//4-1+side,'band':3*n-1+side}.get(h,0)
    raw,p,c=made(n,4614321,dict(base,edges=(m+.1)/n,free=1.))
    lines=raw.splitlines()
    if h=='mobility':
     for j,v in enumerate(p):
      width=44+int(j==0)*(1 if side else -1)
      l=max(0,min(j-width//2,n-1-width))
      lines[-n+v]=f'{l+1} {l+1+width}'
    if h=='active':
     for j,v in enumerate(p):lines[-n+v]=f'1 {20+side}'if j<20+side else f'{j+1} {j+1}'
    write(edge,f'e{ix:02}','\n'.join(lines)+'\n',p,h,side)
  for f in (4,10,12,13,17,18,23):
   model=models[f-1]
   cfg=model['params']
   # For the narrowest profile, define the control with 5.3% room.
   # This leaves a legal witness even at a 5% cut.
   raw,p,c=made(model['n'],810756+f,dict(cfg,slack=max(1.053,cfg['slack'])))
   for pct in (2,5):
    b=c['budget']*(100-pct)//100
    write(stress,f'b{f:02}_{pct}',vary(raw,b),p,'budget',pct,c['budget'])
 print(ix,'threshold cases and 14 budget cuts with legal witnesses')
