from pathlib import Path
b=Path('bin/sparrow')
def fp(t):
 v=0
 for u in ''.join(t.split()):v=(31*v+ord(u))&0xffffffff
 return v
flags=['','\n#pragma GCC target("avx2,popcnt,bmi,bmi2,lzcnt")','\n#pragma GCC target("avx2,popcnt,bmi,bmi2,lzcnt")\n#pragma GCC optimize("unroll-loops")','\n#pragma GCC optimize("unroll-loops")']
s=(b/'cf_bench.cpp').read_text()
for i,f in enumerate(flags):
 t=s.replace('#pragma GCC optimize("O3")','#pragma GCC optimize("O3")'+f).replace('cf_bench p%d','cf'+str(i)+' p%d')
 p=b/('cftrial'+str(i)+'.cpp');p.write_text(t)
 print(p,len(t),fp(t))
