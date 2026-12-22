from workshop import *
import pentad,thermal,solstice
def add(z):
 z=pentad.make(z,67)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,t)
 sub(' static constexpr int mode=67;','')
 sub('  if(mode&128)for(int &x:len)x=1+roll.range(3);','')
 sub('  for(int pass=0;pass<((mode&8)?4:1);pass++){\n   int k=mask^pass;', '  {\n   int k=mask;')
 sub('static const int link[2][5]={{1,3,0,4,2},{3,4,0,1,2}};', 'static const int link[5]={1,3,0,4,2};')
 sub('   for(int h=0;h<((mode&16)?2:1);h++){','   {')
 sub('int f=link[h][a];','int f=link[a];')
 sub('if((mode&1)&&i>0&&attempt','if(i>0&&attempt')
 sub('  if(mode&2){\n   int a=s.p[g-1]', '  {\n   int a=s.p[g-1]')
 sub('  if(!(pentad.mode&4)&&(pentad.mode&3)&&(!(pentad.mode&32)||!more.b)&&pentad.choose','  if(pentad.choose')
 sub('   {\n    \n    Move m;m.a=c[first];', '   do{\n    Move m;m.a=c[first];')
 sub('    return true;\n   }\n  }\n  return false;\n }\n bool choose(State&s', '    return true;\n   }while(false);\n  }\n  return false;\n }\n bool choose(State&s')
 assert 'mode'not in z[z.index('struct Pentad{'):z.index('} pentad;')]
 assert z.count('{')==z.count('}')
 return z
def redwing(z=None):return add(dunlin()if z is None else z)
def pratincole():
 # Joint trial of the two structural leads and the small timing change.
 z=thermal.make(redwing(),4)
 z=solstice.make(z,1)
 return z
if __name__=='__main__':
 tests={n:globals()[n]()for n in sys.argv[1:]}
 if tests:release(tests,level=618,goal=65970)
 else:print(len(redwing()),len(pratincole()))
