"""How accurately do repeated local runs measure a real improvement?
Use matched outputs at common budgets and distinguish fresh cases
from alternate seeds of one family. All numbers are per 25-test run."""
from predict import *
def measurements(arm,tags):
 v=[]
 for t in tags:
  cases=defaultdict(dict)
  for r in csv.DictReader((d/(t+'.csv')).open()):
   if r['name']not in(arm,arm+':r'):continue
   c=r['case'];p=float(r['points']);assert p>0 and 1.50<float(r['time'])<2.30
   cases[c][r['name']]=p
  for c,q in cases.items():
   if len(q)==2:v.append(25*(q[arm]-q[arm+':r']))
 if len(v)<10:return
 sd=st.stdev(v);n=len(v);se=sd/n**.5
 # Rough power calculation for a mean paired difference under a normal
 # approximation, iid samples. The calculation excludes case interaction.
 print('%-14s %3d %+.4f %.4f %.3f   %.3f %.3f %.3f  %4d %4d'%(arm,n,st.mean(v),se,sd,sd/5,sd/10,sd/20,math.ceil((sd*2.8/.1)**2),math.ceil((sd*2.8/.2)**2)))
if __name__=='__main__':
 tags='rowanP rowanT juniperV juniperM wakeD wakeF bondC bondL observeL observeM'.split()+sys.argv[1:]
 print('arm             N    mean  err     SD   SE25  100    400  n for .1 .2')
 for k in ['spinnaker','v38_original','dunlin_min','kagu_min','ruff_min','v36d']:measurements(k,tags)
