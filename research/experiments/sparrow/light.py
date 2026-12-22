"""Make room for larger algorithms without removing fallback searches.
The source before 'struct RNG' is not changed. Map short aliases back
to their original names, then verify against preprocessed C++ tokens.
Use check.py and lexcmp.py before publication."""
from ship import *
from pathlib import Path
import ast,inspect,sys
sys.path.insert(0,'research/experiments/v36')
import packseq as ps

def small(mac,mapping,level=23):
 if '#define Za ' not in mac:return mac
 pos=mac.index('#define Za ')
 start=mac[:pos];payload=mac[pos:]
 ids=set(ps.tokens(mac))
 freq=collections.Counter(ps.tokens(payload))
 keys=re.findall(r'(?m)^#define (\w+) ',payload)
 letters=sorted('ABDEFGHIJKMPQSTUVWXYZCRLO',key=lambda q:freq[q])
 spare=iter(a+b for a in 'qzxjkvpuywmtfbdncgerhs' for b in '0123456789abcdefghijklmnopqrstuvwxyz' if a+b not in ids and a+b not in mapping and a+b not in ('if','do','or','and','asm','y0','y1','yn','j0','j1','jn','tm','is','to','ws','io','id','eq'))
 sub={}
 for a,h in zip(sorted(keys,key=lambda x:-freq[x]),letters[:level]):
  if freq[a]-freq[h]<=2:break
  if freq[h]:
   assert h not in mapping and h not in mapping.values()
   sub[h]=mapping[h]=next(spare)
  sub[a]=h
 z=ps.lex.sub(lambda m:sub.get(m[0],m[0]),payload)
 assert ps.tokens(z)==tuple(sub.get(t,t)for t in ps.tokens(payload))
 return start+z

def squeeze(name,z,n=565,goal=66950):
 if Path('versions/compact',name+'.cpp').exists():raise ValueError(name+' already published')
 raw=b/(name+'.cpp');raw.write_text(safe(z))
 dest=b/(name+'_min.cpp')
 os.environ['SHRINK']=str(n)
 sandbox=dict(pack.__globals__)
 code=inspect.getsource(pack).replace('goal=65020','goal='+str(int(goal))).replace('assert env[\'cr\'](z)<=65536','assert len(z)>0')
 exec(code,sandbox)
 sandbox['pack'](raw,dest);p=dest.with_suffix('.map')
 names=ast.literal_eval(p.read_text())
 # Standard functions must retain their names under the short-name map.
 unmap={names.pop(k):k for k in 'pow log1p sqrt floor ceil round lround fabs hypot atan2 expm1 erfc'.split() if k in names}
 body=dest.read_text()
 if unmap:body=ps.lex.sub(lambda m:unmap.get(m[0],m[0]),body)
 result=small(body,names)
 print('after single-letter aliases',name,ps.cr(result))
 assert ps.cr(result)<=65536
 dest.write_text(result);p.write_text(repr(names))
if __name__=='__main__':
 for name in sys.argv[1:]:
  f=b/(name+'_min.cpp')
  y=small(f.read_text(),ast.literal_eval(f.with_suffix('.map').read_text()))
  print(name,ps.cr(f.read_text()),ps.cr(y),'gain',ps.cr(f.read_text())-ps.cr(y))
