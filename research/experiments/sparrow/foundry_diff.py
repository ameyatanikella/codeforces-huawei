"""Three paired contrasts for each variant and the normalized timing
bonus for Kagu alone. Family means and paired standard errors."""
from predict import *
def analyze(tags):
 tbl=defaultdict(lambda:defaultdict(list))
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   assert float(r['points'])>0
   tbl[tag,r['case']][r['name'].removesuffix(':r')].append(float(r['points'])*25)
 assert len(tbl)==len(tags)*25 and all(len(t)==14 for t in tbl.values()),(len(tbl),set(map(len,tbl.values())))
 def compare(a,b):
  h=[st.mean(t[a])-st.mean(t[b])for t in tbl.values()]
  print('%-20s %-20s %+.4f %.4f %d/%d '%(a,b,st.mean(h),st.stdev(h)/len(h)**.5,sum(v>1.e-7 for v in h),sum(v< -1.e-7 for v in h)),
     *['%+.3f'%st.mean(st.mean(t[a])-st.mean(t[b])for(u,c),t in tbl.items()if u==tag)for tag in tags])
 base='kagu_min';plus='@1.934'
 print('paired: left minus right, gain/25, SE, W/L, separate panels')
 compare(base+plus,base)
 for k in ['fulvetta_min','pintail_min','roller_min']:
  compare(k,base);compare(k+plus,k);compare(k+plus,base+plus);compare(k+plus,base)
 compare('pintail_min'+plus,'fulvetta_min'+plus)
 compare('roller_min'+plus,'pintail_min'+plus)
if __name__=='__main__':analyze(sys.argv[1:])
