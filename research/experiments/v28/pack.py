from pathlib import Path
from shrink import compact
import re,collections
exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
params={'NEW':'3','SPAN':'1','FROM':'30','ODDS':'8','AT':'.5'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('Multi-Agent Collaboration Routing v27b','Multi-Agent Collaboration Routing v28')
cut(' if(reroute&&v>=penStep&&w.total){',' if(g>0){')
cut(' reroute=0;', ' const double lose=')
rep('static int reroute,penStep;','')
rep(' const double heatH=.6,ignore=.5;', ' const double heatH=.6;')
rep(' const int branch=0;','')
cut('     }else if(fraction>=ignore&&int((rng.s>>18)&127)<branch){','    }\n   };','     }\n')
pre('   if(!span||t>=limitF){','''   // A weak join can also be broken by moving a block at its
   // boundary and choosing the new link at the opposite end.''')
pre('    if(!m.type&&fraction>=relaxAt&&int(rng.s>>29&15)<odds){','''    // Early rejection may have left the penalty estimate incomplete.
    // Price the entire rotation before opening a provisional chain.''')
s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
cut('// A provisional missing agent moves between holes.', 'static State stash[64];')
cut(' stepH=6;', ' distant=3;')
cut('  if(soft&&fraction>hStart&&iters%hStep==13){','  if(shortlist&&iters%GRate==0){')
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
 if len(alias)==62:print('CRLF after 62',len(head+body)+(head+body).count('\n'))
 short=next(q+x for q in 'ZYXWV' for x in 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789' if q+x not in counts and q+x not in alias)
 assert short not in counts
 head+=f'#define {short} {name}\n'
 body=re.sub(r'\b'+name+r'\b',short,body)
 alias[short]=name
assert re.sub(r'\b[ZYXWV]\w\b',lambda m:alias.get(m[0],m[0]),body)==before
c=head+body
print('after all',len(c.encode())+c.count('\n'));assert len(c.encode())+c.count('\n')<=65536
Path('compact.cpp').write_text(c)
print('LF/lines/CRLF/aliases',len(c.encode()),c.count('\n'),len(c.encode())+c.count('\n'),len(alias))
