"""New challenge instances sampled independently of any judged scores."""
import random,json,sys
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate
f=Path(__file__).parent;g=Path('bin/dunlin_base')
def panel(s):
 rng=random.Random(s);r=rng.uniform;c=rng.choice
 rows=[]
 for i in range(5):
  a=[(0,1,1),(.35,.9,.72),(.85,.7,.42),(1.6,.55,.15),(4,.26,0)]
  for j,(arcs,win,free) in enumerate(a):
   n=rng.randint(360,500) if (i+j)%5 else rng.randint(150,350)
   p=dict(L0=rng.randint(1500,180000),omu=r(6.3,8.7),osig=r(.55,1.77),omax=50000,
     pin=rng.randint(250,10000),pout=rng.randint(200,10000),qmax=r(50.,100.),
     hnoise=r(.42,2.8),qshape=r(.8,1.5),slack=r(1.07,1.80),gexp=r(.65,2.3),win=win,
     gscale=r(.72,1.),edges=arcs,free=free,span=c([0,0,0,50,120]),rmax=r(.64,1.),rcorr=r(.0,.37))
   if i==0:p.update(slack=r(1.009,1.15),bmode=j%2,otail=c([0.,1.3,1.7]),pinlog=c([0,1]),hnoise=r(.4,1.6),zero=.016)
   if i==1:p.update(gexp=r(1.5,5.),qmax=r(20,62),rmax=r(.25,.6),smooth=c([.0,.15]))
   if i==2:p.update(gscale=r(.35,.83),rmax=r(.86,1.),rcorr=r(.3,.65),qmax=r(74,100))
   if i==3:p.update(clus=r(.14,.45),ncl=c([4,8,16]),shared=r(.1,.82),hubs=r(.0,.18),locality=r(0,.25))
   if i==4:p.update(plant=c([.0,.13,.22]),hnoise=r(.4,3.),win=r(.34,1),rcorr=r(0,.32),riskanti=c([0,1]))
   rows.append(dict(profile=len(rows)+1,n=n,family='mixed_'+str(s)+'_'+str(i)+'_'+str(j),params=p))
 return dict(format=1,engine='physical',profiles=rows)
if __name__=='__main__':
 for label,seed in [('one',72197213),('two',84710153),('three',43175843),('four',99113567)]:
  obj=panel(seed)
  generate(obj,seed+13,2,str(g/label),6)
  print(label,flush=True)
