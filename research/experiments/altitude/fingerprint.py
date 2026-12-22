from pathlib import Path
def digest(s):
 a,b=2166136261,5381
 for c in s.strip():
  a=(a^ord(c))*16777619&0xffffffff
  b=(b*33+ord(c))&0xffffffff
 return len(s.strip()),a,b
for name,raw,clean in [('v39b',(65120,2114530359,3849293937),(62638,2767924881,2037724525)),('sundial',(64855,2319229946,432439642),(62009,2965503860,2810599396))]:
 s=Path('versions/compact/'+name+'.cpp').read_text()
 print(name,digest(s),digest(s)==raw,digest(''.join(s.split()))==clean)
 assert digest(''.join(s.split()))==clean
 if name=='v39b':
  assert digest(s.replace('#include  <vector>','#include <vector>'))==raw
  print('v39b agrees with the listing after a single space is removed from its vector include')
