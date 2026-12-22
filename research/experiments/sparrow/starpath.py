"""Produce single-policy implementations after the common trial."""
from polaris import *
def trim(z,m):
 mix=m&(128|256|512)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 def between(a,e,repl=''):
  nonlocal z
  start=z.index(a);end=z.index(e,start+len(a))
  z=z[:start]+repl+z[end:]
 between('  int from=max(lo[u],0),','  double rep=0;', '' if (m&15)in (3,4,5,7)else z[z.index('  int from=max(lo[u],0),'):z.index('  double rep=0;',z.index('  int from=max(lo[u],0),'))])
 if (m&15)in (3,4,5,6,11,12):between('  int prev=s.at(i+1);\n  double keep=', '  double predicted=')
 if not m&4096:sub('   if(policy&4096)pg-=.75*(rep>.2);','')
 sub('  int m=z.mode;','')
 sub('  double k=m&256?.58:m&512?1.17:.84;', '  double k='+('.58'if m&256 else '1.17'if m&512 else '.84')+';')
 sub(' auto &pr=polar;int policy=pr.mode,model=policy&15;', ' auto &pr=polar;')
 sub('   if((policy&128)==0)value=pg;', '' if m&128 else '   value=pg;')
 sub('if(pr.on()&&(policy&(128|256|512))&&count)','if(pr.on()&&count)')
 sub('pr.tilt()',('.40'if m&16 else '1.'if m&32 else '1.45'if m&64 else '.76'))
 between('struct CompassPool{','} polar;', '''struct CompassPool{
 double phase=0;
 bool on()const{return phase>='''+('.37'if m&1024 else '.035')+'&&phase<='+('.68'if m&2048 else '.98')+''';}
'''+(''' double pred[505][24];
 int neighbor[505][24],degree[505];
'''if mix else ''))
 if not mix:
  between('struct CompassPool{','} polar;','static double phase0;\n')
  sub('} polar;','')
  sub('polar.phase=frac;','phase0=frac;')
  sub(' auto &pr=polar;\n double score0[24];','')
  sub('  if(pr.on()){','  if(phase0>='+('.37'if m&1024 else '.035')+'&&phase0<='+('.68'if m&2048 else '.98')+'){')
  sub('score0[k]=score0[k-1];','')
  sub('score0[k]=pg;','')
  between(' pr.degree[u]=0;','\n}\nstatic double initialExtraPrice')
  between(' auto &z=polar;','\n}\nstatic void initQ')
  sub('fill_n(polar.degree,N,0);','')
 assert z.count('{')==z.count('}') and 'envs("MODE"'not in z and 'policy&'not in z
 return z
def target(m,base=None):
 return trim(make(dunlin()if base is None else base,m),m)
if __name__=='__main__':
 for m in [3,4,5,6,8,9,20,36,132,260,516,1030]:
  z=target(m);print(m,len(z))
