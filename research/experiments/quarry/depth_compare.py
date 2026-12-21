from pathlib import Path
import statistics as st,sys
data=[]
for p in (Path('bin/quarry')/sys.argv[1]).glob("test*.log"):
 rows=[list(map(float,s.split()[1:]))for s in p.read_text().splitlines()if s.startswith('test ')]
 if rows:
  assert len(rows)==9
  data.append(rows)
print(len(data),'traces, total pool',sum(t[0][1] for t in data))
for j,name in enumerate('unchanged half quarter threeQuarters all late early redundant surplus'.split()):
 v=[q[j][3]-q[0][3]for q in data]
 print('%-14s mean slots %5d sum gain %.6f vs original %+.6f SE %.6f W/L/T %2d/%2d/%2d mean time %.4f'%(name,st.mean(t[j][2]for t in data),sum(t[j][3]for t in data),sum(v),st.stdev(v)*len(v)**.5,sum(x>0 for x in v),sum(x<0 for x in v),sum(x==0 for x in v),st.mean(t[j][4]for t in data)))
