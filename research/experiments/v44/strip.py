"""Remove experimental switches and unused measurement outputs before release."""
import re
def simplify(t,ver='v44'):
 t=t.replace('Routing v38.', 'Routing '+ver+'.')
 t=t.replace('double fixed=0,assign=0,unc=0,ac=0,unc2=0;', '')
 t=t.replace('  fixed=0;\n','').replace('   fixed+=INV_B*(PIN[u]*L0+POUT[u]*O[u]);\n','')
 t=t.replace('  assign=hung(N,pos,a,b,bypos)+fixed;', '  hung(N,pos,a,b,bypos);')
 if 'struct Dual44' in t:
  t=t.replace('int mate[505],bypos[505];', '')
  t=t.replace('double hung(int n,double c[][505],double*r,double*s,int*match)', 'void hung(int n,double c[][505],double*r,double*s)')
  t=t.replace('  double q=0;\n  for(int j=0;j<n;j++)match[p[j]-1]=j,q+=c[p[j]-1][j];\n  return q;\n','')
  t=t.replace('hung(N,pos,a,b,bypos);','hung(N,pos,a,b);').replace('double arcs(double qq,double f)','void arcs(double qq,double f)').replace('return hung(N+1,link,mu,nu,mate);','hung(N+1,link,mu,nu);')
  t=t.replace('  if(0&&((r>>26)&1)){\n   int j=s.pos[u]+int(r>>23&7)-3;if(unsigned(j)<unsigned(N))u=s.p[j];\n  }\n','')
  t=t.replace('  if(0&&((a>>26)&1)){\n   int j=s.pos[u]+int(a>>23&7)-3;if(unsigned(j)<unsigned(N))u=s.p[j];\n  }\n','')
  t=t.replace('   if(1==1)z+=','   z+=')
  t=re.sub(r'^   if\([01]==2\)z-=.*\n|^   if\(0==1\)z\+=.*\n|^   obs\[u\]\+=.*\n','',t,flags=re.M)
  if 'row[u]=0*' in t:
   t=re.sub(r'^ double row\[505\].*\n|^   double h1=endpoint.*\n|^   (?:row\[u\]|col\[v\])=0\*.*\n|^  z-=finder.row\[x\].*\n','',t,flags=re.M)
   if '   z+=clamp((sv(u,v)*slope' not in t:
    t=t.replace('   int v=s.p[k];\n   double z=regret(s,k)/unit;','   double z=regret(s,k)/unit;')
  t=t.replace(',obs[505]={};',';')
  t=t.replace('  if(finder.nl','  if(finder.nl')
  t=t.replace('  return sum*.5*0.52;', '  return sum*.26;')
  if 'return sum*.26;' in t or 'sum*.5*' in t:t=t.replace('// The positional and transition relaxations distribute the whole difference\n// between the linear upper bound and a legal route over its N+1 boundaries.\n// Include one half of each endpoint\'s excess incident bill at the join.\n// Every term is nonnegative (up to floating point) on legal routes.', '''// Use the two assignment duals to identify expensive transitions.
// The request score below discounts the incident bill and uses a
// separate risk weight. Feasibility and objective tests are unchanged.''')
 return t
