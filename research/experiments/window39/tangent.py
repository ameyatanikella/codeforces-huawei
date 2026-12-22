"""Check the tangent upper bound on unpruned layers with v39b's original cost."""
import subprocess as sp,re
from pathlib import Path
d=Path('bin/window39')
s=Path('research/sources/former_names/solver_v39b.cpp').read_text()
s=s.replace('  considerRoute(s,p);','''  if(!validOrder(p)||price!=1.0||c>B)abort();
  double gain,risk;fullGE(p,gain,risk);
  const double x0=1/slope;
  double upper=log(x0)+slope*(Qsum+gain-x0)-c*INV_B-0.002*risk;
  considerRoute(s,p);
  fprintf(stderr,"%.12f %.12f %.12g %d\\n",100*exp(BEST_F)/U,100*exp(upper)/U,100*(exp(upper)-exp(BEST_F))/U,int(fabs(Qsum+gain-x0)<1e-7));''')
s=s.replace('else exactWindowDP(cur,min(TL*0.25,elapsed()+0.45));','else exactWindowDP(cur,elapsed()+10.);return 0;')
f=d/'tangent.cpp';f.write_text(s)
sp.run(['clang++','-march=native','-O3','-std=c++23',f,'-o',d/'tangent'],check=True)
for batch in ['s1217a','contrast100']:
 for p in sorted((Path('bin/cf_local/cases')/batch).glob('p13_*.in')):
  r=sp.run([d/'tangent'],stdin=p.open(),check=True,stderr=sp.PIPE,text=True,timeout=10)
  best=min((z.split()for z in r.stderr.splitlines()),key=lambda x:float(x[2]))
  print(batch,p.stem,*best)
  assert abs(float(best[2]))<1.e-8 and int(best[3])==1
