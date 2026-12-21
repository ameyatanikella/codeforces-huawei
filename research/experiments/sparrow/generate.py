import sys,json,random
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate
# Independent challenge panels. Vary both shape and size; do not infer instance numbers.
families=[
 # edges, half width, free, gain exponent, risk corr, grouped, handoff, heavy price, plant
 (0,1,1,1,0,0,0,0,0),
 (0,.9,.6,3,.0,.3,.0,1,0),
 (0,.9,.2,2,.2,0,.1,0,.2),
 (0,.45,.3,.6,.1,.25,.0,0,0),
 (0,.27,.1,1,.4,.0,.28,0,.08),
 (.35,.6,.2,2,.5,.4,0,0,.13),
 (.5,.8,.75,1,0,.15,.2,1,0),
 (.5,.75,.5,1,.3,0,.2,0,.2),
 (1,.8,1,1,.6,0,0,0,0),
 (1,.8,.35,2,.0,.4,.1,0,0),
 (1.5,.9,.7,3,0,.15,.1,1,.1),
 (2,.75,.5,2,0,.35,0,0,0),
 (3,.85,.2,2,.4,.2,.0,0,.25),
 (3,.5,.45,1,0,.1,.0,0,.2),
 (4,.5,.35,1,0,.3,0,0,0),
 (6,1,.6,2,.2,.4,0,1,0),
 (8,.65,.25,1,0,.0,.35,0,.2),
 (1,.14,0,1,.2,.2,.2,0,0),
 (0,.17,.3,1,.5,0,0,1,.05),
 (0,1,1,6,.35,.2,0,1,0),
 (1,.6,.5,1,.0,0,.25,0,0),
 (0,.7,.35,3,.2,.2,0,0,.05),
 (2,.45,.0,1,.3,.4,.12,0,.2),
 (.15,.7,.6,2,0,0,0,0,0),
 (2,.85,.5,.7,0,.25,0,1,.2),
]
def models():
 prof=[]
 for i,(arcs,win,free,power,corr,clus,loc,heavy,plant) in enumerate(families):
  params=dict(edges=arcs,win=win,free=free,gexp=power,rcorr=corr,clus=clus,locality=loc,pinlog=heavy,plant=plant,shared=.35,ncl=[5,12,25][i%3],hnoise=[2.,99.,.8,4.][i%4],slack=[1.05,1.12,1.48,1.7,2.1][i%5],rmax=[1.,.58,.9][i%3],L0=[2000,35000,5800][i%3],pin=2000,omu=7.5,osig=[.52,1.,1.3][i%3],omax=12000,pout=2000,bmode=int(i%4==1))
  n=[500,380,490,315,450,420,270,495,365][i%9]
  prof.append(dict(profile=i+1,n=n,params=params,family='varied'+str(i+1)))
 return dict(format=1,engine='physical',profiles=prof)
if __name__=='__main__':generate(models(),int(sys.argv[1]),int(sys.argv[2]),'bin/sparrow/'+sys.argv[3],6)
