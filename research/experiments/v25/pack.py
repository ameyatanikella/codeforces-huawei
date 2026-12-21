from pathlib import Path
from shrink import compact
import re,collections
exec(open("b7.py").read().rsplit('put("lab.cpp")',1)[0])
params={'DP':'5','START':'.7','BOUND':'2.2','X':'2.2','RAMP':'4'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('static long kk[10];','')
rep('kk[layers-depth]++;','')
rep('Multi-Agent Collaboration Routing v24','Multi-Agent Collaboration Routing v25')
cut('// A rejected block rotation', 'static int invK,', '''// Rank the incoming alternatives by their contribution after charging the
// price of the origin. The current order supplies the outgoing alternatives.
''')
cut('static int layers;', 'static double origin,extension,recovery;', '''// Each recursion level applies one rotation and opens its weakest new
// link. A branch that still owes part of the original loss may continue
// through the best admissible extension. Only one descendant is explored
// per depth. Failure applies the inverse rotations in reverse order.
static int layers;
''')
pre('  double best=depth?-extension:0.,remain=0;', '''  // room already includes the one random draw. Keep the best negative
  // remainder above the search cutoff. No extra draw is made at depth.''')
rep('   // requires the original draw after BOTH moves and penalties.', '   // requires the original draw over the complete chain and penalties.')
rep('static bool pairStep(', 'static bool chainStep(')
s=s.replace('pairStep(','chainStep(')
s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
put('release.cpp')
# Macro aliases are expanded back to the original tokens by the compiler.
# Define them after the platform-specific headers. Preserve all platform branches.
s=compact(s)
n=s.index('struct RNG')
head,body=s[:n],s[n:]
before=body
counts=collections.Counter(re.findall(r'\b[a-zA-Z_]\w*',body))
alias={}
for name in sorted(counts,key=lambda k:-((len(k)-2)*counts[k]-len(k)-12)):
 if len((head+body).encode())+(head+body).count('\n')<=65000:break
 if len(name)<=3 or name.startswith('_'):continue
 short='Z'+'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789'[len(alias)]
 assert short not in counts
 head+=f'#define {short} {name}\n'
 body=re.sub(r'\b'+name+r'\b',short,body)
 alias[short]=name
assert re.sub(r'\bZ\w\b',lambda m:alias.get(m[0],m[0]),body)==before
c=head+body
assert len(c.encode())+c.count('\n')<=65536
Path('compact.cpp').write_text(c)
print('LF/lines/CRLF/aliases',len(c.encode()),c.count('\n'),len(c.encode())+c.count('\n'),len(alias))
