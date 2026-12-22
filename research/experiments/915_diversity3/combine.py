from build import *
n=(d/'nearest.cpp').read_text()
l=(d/'loop.cpp').read_text()
def combine(a):
 z=(d/(a+'.cpp')).read_text()
 return z[:z.index('static void anneal(')]+l[l.index('static void anneal('):]
v={'policy':combine('crowd'),'harmony':combine('unite'),'toggle':combine('splice')}
for a,s in v.items():assert 'focus=novel' in s
compile_cases(v,sys.argv[1:])
