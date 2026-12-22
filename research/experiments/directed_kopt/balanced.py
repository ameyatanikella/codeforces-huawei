from panels import *
def select(seed,idx):
 # Match aggregate scatter under old controls. Do not use raw test identifiers.
 a=mix(seed,False);r=random.Random(seed+4924329);c=r.choice;f=r.uniform
 ns=[r.randint(125,225) for _ in range(3)]+[r.randint(240,350) for _ in range(6)]+[r.randint(365,478) for _ in range(9)]+[500]*7
 r.shuffle(ns)
 for v in a['profiles']:
  i,h=divmod(v['profile']-1,5);p=v['params']
  v['n']=ns.pop()
  if h==0:p.update(edges=c([0,.15,.5,.9]),free=c([1,.48,.8]),win=f(.5,.94),locked=0)
  if h==1:p.update(edges=c([.6,1.,1.4,2.]),win=f(.3,.79),free=f(.18,.8))
  if h==2:p.update(edges=f(.6,2.6),free=f(.01,.5),win=f(.35,.95),locked=c([0,0,0,.014]))
  if h==3:p.update(edges=f(1.2,4.3),free=f(.0,.3),win=f(.24,.93))
  if h==4:p.update(edges=f(3.,8.1),free=c([0,0,.13,.7]),win=f(.16,.61))
  if i==1:p.update(gexp=f(.87,2.75),qmax=f(35.,90.))
  if i==2:p.update(rmax=f(.83,1.),gscale=f(.61,.92),rcorr=c([f(.1,.56),f(.04,.36)]))
  if i==3:p.update(clus=f(.18,.48),shared=f(.2,.9))
  if i==4:p.update(plant=c([0,0,.08,.35,.61]),chain=c([3,6,8]),chainfrac=f(.15,.65))
  if h!=0 or i>0:p['slack']+=f(.02,.19)
  if idx%4==1 and i!=2:p['gscale']=c([1.,1.,f(.84,1.)])
  if idx%3==0:p.update(hnoise=f(.68,3.4),span=c([0,0,45,85,165]))
 return a
def build(ids):
 for num in ids:
  seed=8674485327+1734637*num
  generate(select(seed,num),seed+76939,2,str(g/('balance'+str(num))),6)
  print('generated',num,flush=True)
if __name__=='__main__':build(range(1,6))
