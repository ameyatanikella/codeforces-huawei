import json,csv,statistics as st,sys
from collections import defaultdict
from compare_seeds import rows,seeds
from pathlib import Path
d=Path(__file__).parent
def summarize(arm,pairs):
 z=defaultdict(list)
 for tag,folder in pairs:
  a=rows(tag)
  for row in json.loads((d/(folder+'.json')).read_text())['cases']:
   f=row['id'];x,y=([a[k][f,s]for s in seeds]for k in ('tempo',arm))
   z[row['profile']].append([row['n'],row['arcs']/row['n'],row['mean_span']/row['n'],st.mean(x),st.stdev(x),st.mean(y)-st.mean(x),min(y)-min(x),*map(lambda a,b:a-b,y,x)])
 with (d/(arm+'_families.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['profile','size','edge_density','mobility','tempo','tempo_sd','delta','worst_delta',*seeds])
  for g,values in sorted(z.items()):
   r=[st.mean(x)for x in zip(*values)];w.writerow([g]+r)
   print(g,*[round(x,3)for x in r[:7]])
if __name__=='__main__':summarize(sys.argv[1],[v.split(':')for v in sys.argv[2:]])
