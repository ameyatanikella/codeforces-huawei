from build import *
from vacancy import vacancy
def flex(z,mode=None,probe=False):
 z=vacancy(z,mode,probe)
 p=(D/'flexible.inc').read_text()
 if probe:
  p=replace(p,'static bool vacancy(', 'static bool attempt0(')
  p=replace(p,'  int l=s.p[x-1]', '  ++calls[n];int l=s.p[x-1]')
  p=replace(p,'     turnOver(m,diff);return true;', '     ++wins[n];turnOver(m,diff);return true;')
 z=section(z,'// One equal-sized block',('static bool vacancy(' if probe else 'struct Filter{'),p+'\n')
 z=replace(z,'vacRate=(vacMode&64)?15:(vacMode&128)?127:47;', 'vacRate=(vacMode&64)?63:(vacMode&128)?511:127;')
 return z
if __name__=='__main__':
 from cpu import cpumany
 f=flex(kagu());a=flex(kagu(),None,True)
 if len(sys.argv)>1:
  cpumany({'flex':f})
  compile_one('flexAud',a)
 else:print(len(f),len(a))
