import os,collections,re,sys
def safe(z):return z
def pack(raw,dest):
 file=Path('research/experiments/v36/packseq.py')
 env=dict(__file__=str(file),__name__='packseq')
 exec(compile(file.read_text().replace('ZYXVUWQJKHLTBCPGF','ZYXVUWQJKHLTBCPGFRDASOENIM'),str(file),'exec'),env)
 solve=env['solve']
 s=raw.read_text()
 goal=65020
 if os.getenv('SHRINK'):
  pre='''alignas abs array assign atof atoi auto back begin bool break c_str char chrono class clamp clear clock const constexpr continue copy copy_backward copy_n data double else emplace_back empty end exp explicit fabs false fill fill_n first float floor fmod for fputs fread front function getenv greater infinity inline int int16_t int32_t isfinite log long lower_bound main max max_element memcpy memmove memset min min_element move now nth_element nullptr numeric_limits operator pair partial_sort pop pop_back priority_queue push push_back rbegin rend reserve resize return reverse reverse_copy rotate round second short sign size size_t sizeof sort static std stdin stdout steady_clock scanf printf fprintf stderr string strtoull struct swap template to_string top true uint16_t uint32_t uint64_t unsigned using vector void while RNG T_START CPU_START CPU_BUDGET elapsed envs'''.split()
  rawhead=s[:s.index("struct RNG")]
  s=s[len(rawhead):]
  ids=collections.Counter(t for t in env['tokens'](s) if re.fullmatch('[a-zA-Z]\\w{2,}',t) and t not in pre)
  banned=set(env['tokens'](s+rawhead))
  candidates=iter(a+b for a in 'qzxjkvpuywmtfbdncgerhs' for b in 'abcdefghijklmnopqrstuvwxyz0123456789' if a+b not in banned and a+b not in ['if','do','or','and','asm','y0','y1','yn','j0','j1','jn','tm','is','to','ws','io','id','eq'])
  table={i:next(candidates) for i in sorted(ids,key=lambda i:-(len(i)-2)*ids[i])[:int(os.environ['SHRINK'])]}
  def sub(x,t):return env['lex'].sub(lambda m:t.get(m[0],m[0]),x)
  y=sub(s,table);assert sub(y,{v:k for k,v in table.items()})==s
  s=rawhead+y
  dest.with_suffix('.map').write_text(repr(table))
 z=solve(s,goal,14,32)
 assert env['cr'](z)<=65536
 dest.write_text(z)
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
