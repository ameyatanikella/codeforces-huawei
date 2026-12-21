import statistics as st,csv,math,collections
from bench import *
d=collections.defaultdict(dict)
for r in csv.DictReader((D/'trials.csv').open()):
 d[r['arm']][r['case']]=float(r['score'])
base={k:st.mean([d[a][k] for a in ['kagu','kagu:r']])for k in d['kagu'].keys()&d['kagu:r'].keys()}
for nam,control in [('all',base),('paired exact',d['ideas:0'])]:
 print(nam,'control - scores are paired, scaled per 25')
 for a in (['ideas:0','kagu@1.53158','ideas:63','ideas:95','thin','lean','o1','lbe']if nam=='all' else ['ideas:'+str(b)for b in [1,2,4,8,16,32,63,95,128]]):
  vals=[25*(d[a][k]-control[k])for k in d[a].keys()&control.keys()]
  if not vals:continue
  se=st.stdev(vals)/len(vals)**.5
  print('%16s %4d %+.3f ± %.3f  %+.3f .. %+.3f   %d/%d'%(a,len(vals),st.mean(vals),se,st.mean(vals)-1.96*se,st.mean(vals)+1.96*se,sum(x>1e-7 for x in vals),sum(x<-1e-7 for x in vals)))
