import csv,collections,statistics as st,sys
from bench import D
ds=collections.defaultdict(lambda:collections.defaultdict(dict))
for r in csv.DictReader(open(D/(sys.argv[1]+'.csv'))):
 c=r['case'];ds['Tight budget' if 'budget' in c else 'General'][r['arm']][c]=r
for grp,t in ds.items():
 print(grp,'arm n +/25 se W ms scans overΔ gain vs O1 SE')
 for arm,m in sorted(t.items()):
  v=[float(q['gain']) for q in m.values()];w=[int(q['calls'])for q in m.values()]
  reg=[(float(m[c]['gain'])-float(t['orig1:0'][c]['gain']))*25 for c in m.keys()&t['orig1:0'].keys()]
  print(arm,len(v),round(st.mean(v)*25,4),round(st.stdev(v)*25/len(v)**.5,4) if len(v)>1 else 0,sum(x>1.e-7 for x in v),round(st.mean(float(q['time'])for q in m.values())*1000,1),round(st.mean(w),1),sum(int(q['count'])for q in m.values()),round(st.mean(reg or [0]),4),round(st.stdev(reg)/len(reg)**.5,4) if len(reg)>1 else 0)
