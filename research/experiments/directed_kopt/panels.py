from common import *
from inputs import panel,generate
def mix(seed,heavy):
 a=panel(seed);r=random.Random(seed*5+51)
 for v in a['profiles']:
  i,h=divmod(v['profile']-1,5);p=v['params']
  # Keep distinct profiles for cost, edge gains, risk, clusters, planted paths.
  # Broaden the budget distribution after the first suite often scored below 32.
  v['n']=r.choice([420,480,500,500,500]) if heavy else r.choice([135,185,230,270,320,380,435,500,500])
  p['slack']+=r.uniform(.04,.22)
  if i==0 and h in [0,3]:p.update(slack=r.uniform(1.003,1.09),bmode=1,otail=0.)
  if i==1 and h%2:p.update(chain=r.choice([3,5,8]),chainfrac=r.uniform(.15,.78),anti=r.choice([-1,0,1]))
  if i==2:p.update(gscale=r.uniform(.54,.91),rmax=r.uniform(.94,1.0))
  if i==3 and h==4:p.update(bands=r.choice([31,57,83]),locked=.019,edges=1.,span=0)
  if i==4 and h==0:p.update(plant=.12,chain=4,chainfrac=.4)
  if h==2:p.update(locked=r.uniform(0,.08))
  if h==3 and r.random()<.5:p.update(span=r.choice([25,90]))
  if h==4 and i in [0,1]:p.update(edges=r.uniform(4.,8.),win=r.uniform(.22,.55))
 return a
if __name__=='__main__':
 for num,seed in enumerate([19776333,18017229,33801143,56012019]):
  generate(mix(seed,num%2),seed+179,2,str(g/('arena'+str(num+1))),6)
