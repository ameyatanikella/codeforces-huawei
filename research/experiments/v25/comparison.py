from pathlib import Path
import csv,math,statistics as st,sys,collections
rows=collections.defaultdict(dict)
data=list(csv.DictReader(open('language.csv')))
assert len(data)==100
for r in data:
 assert r['valid']=='1' and not r['log']
 rows[r['file']][r['arm']]=r
base=Path(sys.argv[1])
def edges(case,arm):
 seq=list(map(int,(base/(Path(case).stem+'_'+arm+'.out')).read_text().split()))
 assert sorted(seq)==list(range(1,len(seq)+1))
 return set(zip(seq,seq[1:]))
with open('v25_comparison.csv','w')as f:
 w=csv.writer(f);w.writerow('case v20_cpp23 v24_cpp20 v24_cpp23 v25_cpp23 language_change_v24 v25_minus_v24 v25_minus_v20 v25_QG v25_cost_effect v25_risk_effect changed_links link_count v25_budget_fraction v25_wall_s v25_peak_MiB'.split())
 groups=[]
 for case,z in sorted(rows.items()):
  scores=[float(z[k]['points'])for k in ('v20','legacy24','v24','v25')]
  b,l,p,q=scores;x,y=z['v24'],z['v25']
  t=q-p;wt=t/math.log1p(t/p) if t else p
  c=wt*(int(x['cost'])-int(y['cost']))/int(x['B'])
  e=wt*.002*(float(x['E'])-float(y['E']))
  orig=edges(case,'v24');new=edges(case,'v25')
  ch=len(orig-new);groups.append((ch/len(orig),q-p))
  w.writerow([case]+[f'{i:.10f}' for i in scores+[p-l,t,q-b,t-c-e,c,e]]+[ch,len(orig),round(int(y['cost'])/int(y['B']),9),y['time'],y['peak_mib']])
print('directed links changed, median/mean/same orders',round(st.median(g[0]for g in groups),4),round(st.mean(g[0]for g in groups),4),sum(x[0]==0 for x in groups))
