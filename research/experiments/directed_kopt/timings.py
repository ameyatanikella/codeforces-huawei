import csv,statistics as st,pathlib as p
k=p.Path(__file__).parent
for run in ('','12'):
 values=list(csv.DictReader((k/('calibration'+run+'.csv')).open()))
 for x in csv.DictReader((k/('capacity'+run+'_cf.csv')).open()):
  a=[v for v in values if v['family']==x['family']]
  assert all(abs(float(x['initial'])-float(z['initial']))<1.e-5 for z in a)
  steps=[int(v['steps'])for v in a];mid=st.median(steps)
  print(run or '07',x['family'],'steps CF',x['steps'],'local',mid,'est TL %.3f scatter %.4f'%(float(a[0]['tl'])*int(x['steps'])/mid,st.stdev(steps)/mid))
