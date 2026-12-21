from pathlib import Path
from shrink import compact
import re,collections
exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
params={'BACK':'0','KIND':'0','CT':'.6','FOC':'3','LIFE':'17','FR':'8'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('Multi-Agent Collaboration Routing v26b','Multi-Agent Collaboration Routing v27')
rep('static int tick,timeoutR,focus;', '''// Store the last failed attempt to use the new join from the end of
// the right block to the start of the left block. The key survives a
// shift of the whole interval. The value changes proposal ranking only.
static int tick,timeoutR;''')
rep('static unsigned short dead','static int dead')
rep('tick=int((iters>>10)&65535);','tick=1+timeoutR+int(iters>>10);')
rep('uint16_t(tick-dead[x][y])','tick-dead[x][y]')
rep('focus=3;','')
cut('    int x=i1,y=j2;', '    if(tick-dead[x][y]', '''    int x=j1,y=i3;
''')
if params['BACK']=='0':
 rep('static unsigned short rootDead[505][505];','')
 cut(' const int back=', ' const double lose=','')
 cut('     auto& flag=rootDead', '     prevDepth=', '')
 rep('}else flag=tick;','}')
else:
 rep('static unsigned short rootDead','static int rootDead')
 rep('uint16_t(tick-flag)','tick-flag')
if 'dualR=0;' in s:
 rep('static double dualR;','')
 rep(' dualR=0;','')
 rep('-dualR*(res[x]+bid[y])','')
pre('    if(fraction>=startCredit', '''    // A single poor link can dominate the first move. Screen the
    // retained part against a dual estimate. Neither this estimate
    // nor the extra screening allowance enters the acceptance test.''')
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
