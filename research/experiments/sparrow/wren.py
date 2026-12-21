from rhythm import *
from light import squeeze

def select(z,m):
 # Specialize the search, discarding the alternative strategies.
 z=rhythm(z,m).replace(f' constexpr int policy={m};\n','')
 a=z.index('    int p=int(.5+8*clamp(.55-')
 h=z.index('   }\n   if(soft&&frac>=reflect',a)
 middle=z[a:h]
 expr=middle.split('case '+str(m)+':')[1].split('break;')[0]
 keep=''.join(x+'\n'for x in middle.splitlines()[:2]if x[8]in expr.split('=')[-1]or ('='+x[8])in expr)
 z=z[:a]+keep+'    '+expr+'\n'+z[h:]
 assert 'policy' not in z and 'case 14:' not in z
 return z
def wren(m=1):return select(direct(linnet(),20),m)
def hobby(m=2):return select(direct(clean_h(),48),m)
if __name__=='__main__':
 for name,fn,k in zip(('wren','hobby'),(wren,hobby),sys.argv[1:]):squeeze(name,fn(int(k)),535,66500)
