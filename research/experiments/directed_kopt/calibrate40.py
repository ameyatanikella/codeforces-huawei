from calibrate23 import *
def collect(ver):
 n='testspeedpathlk'+ver
 name='calibration'+ver+'.csv'
 if (k/name).exists():return
 data=inspect.getsource(use).split(' for x in csv.DictReader')[0].replace('def use(', 'def local_capacity(').replace('write(n,make());cc(n)','cc(n)').replace('calibration.csv',name)
 ns=globals();exec(data,ns)
 ns['local_capacity'](n)
def compare_machine(ver):
 values=list(csv.DictReader((k/('calibration'+ver+'.csv')).open()))
 for x in csv.DictReader((k/('capacity'+ver+'_cf.csv')).open()):
  a=[v for v in values if v['family']==x['family']]
  assert all(abs(float(x['initial'])-float(z['initial']))<1e-5 for z in a)
  steps=[int(v['steps'])for v in a];mid=st.median(steps)
  print(ver,x['family'],'CF',x['steps'],'local',mid,'TL %.3f scatter %.4f'%(float(a[0]['tl'])*int(x['steps'])/mid,st.stdev(steps)/mid))
if __name__=='__main__':
 for v in ['40','44']:
  collect(v)
  if (k/('capacity'+v+'_cf.csv')).exists():compare_machine(v)
