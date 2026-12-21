import math,csv,os,statistics as st
from pathlib import Path
D=Path(os.environ['D']);id='motion0'
L=[]
for f in (D/id).glob('*_breadth.err'):
 if int(f.name.split('_N')[1].split('_')[0])<200:continue
 b=[list(map(float,x.split()[1:]))for x in f.read_text().splitlines()if x.startswith('CUTS ')]
 if len(b)!=10:continue
 L.append(b)
for group in [L,[t for t in L if t[0][3]>.99],[t for t in L if t[0][3]<=.99]]:
 print(len(group))
 if not group:continue
 z=zip(*group)
 data=[list(map(st.mean,zip(*values)))for values in z]
 for i in range(3,6):
  # Fit y=1-exp(-a*x^b) via OLS on the complementary log-log scale.
  x=[math.log(v[1])for v in data];y=[math.log(-math.log(max(1e-6,1-v[i])))for v in data];s=st.linear_regression(x,y)
  print(i,round(math.exp(s.intercept),3),round(s.slope,3),' '.join('%.2f'%v[i]for v in data))
