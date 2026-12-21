"""Does the adaptive recovery reward correspond to better route quality?
Use means per policy and compare directions on the other set of inputs."""
from predict import *
b=Path('bin/sparrow')
def table(t):
 rows=defaultdict(list)
 for r in csv.DictReader((d/(t+'.csv')).open()):
  n=r['name']
  if not n.startswith('resin:'):continue
  if n in ('resin:8192','resin:207'):continue
  a=next(v.split()for v in (b/t/(r['case']+'_'+n+'.log')).read_text().splitlines()if v.startswith('resin '))
  m,it,ac,n0,n1,calls,checks,w0,w1,c0,c1=map(int,a[1:]);w=w0+w1
  assert calls==n0+n1>0 and w and float(r['points'])>0
  rows[m].append([float(r['points'])*25,math.log(it),math.log(ac),math.log(w),math.log(w/calls),math.log(w/(c0+c1)),n1/calls,math.log(calls)])
 assert len(rows)==46 and all(len(g)==25 for g in rows.values()),(t,len(rows))
 return list(zip(*(list(map(st.mean,zip(*v)))for k,v in sorted(rows.items()))))
A=table('resinA');B=table('resinH')
print('46 policies on 25+25 inputs. Correlation with mean local points by policy')
print('property          repeatability  Alpine  Heath  A to H H to A  combined')
for name,x,y in zip(['score','log proposals','accepted','rescues','success rate','per work unit','broad share','starts'],A,B):
 avg=lambda x,y:[u+v for u,v in zip(x,y)]
 print('%-17s %+.3f    %+.3f  %+.3f  %+.3f %+.3f  %+.3f'%(name,corr(x,y),corr(x,A[0]),corr(y,B[0]),corr(x,B[0]),corr(y,A[0]),corr(avg(x,y),avg(A[0],B[0]))))
