from pathlib import Path
from shrink import compact
import re,collections
exec(open('build7.py').read().rsplit("put('lab.cpp')",1)[0])
params={}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('static long retryCnt,retryOK;','')
rep('++retryCnt;','')
rep('retryOK++;','')
rep('static int repeatK,invK, invQ[505][12],nr[505],adjK;', 'static int invK,invQ[505][12],nr[505];')
rep(' int next[505][16],prev[505][16];',' int next[505][16];')
rep('  for(int i=0;i<N;++i)prev[s.p[i]][slot]=s.at(i-1);\n','')
rep('  int n=min(invK,nr[v]),extra=recent.count>=8?repeatK:0;','  int n=min(invK,nr[v]);')
rep('limit+n+2*extra','limit+n')
cut('   else if(z<limit+n)i=s.pos[invQ','   if(j==i||j==i-1)continue;', '   else i=s.pos[invQ[v][z-limit]]+1;\n')
cut('   bool side=(t&1);int len;','   int a=min(i,j),b=max(i,j),k;', '   bool side=t&1;int len=1+t/(2*span);\n')
rep(' repeatK=0;\n','')
rep('adjK=1;','')
rep('const double slack=.0,back=0;','')
rep('+slack*scale;',';')
rep('d+coin*(1+back),price,pressure,rng','d+coin,price,pressure')
rep('const Move&m,double room,double price,double pressure,RNG&r){','const Move&m,double room,double price,double pressure){')
cut('    if(gratis>0','    if(d+grant>bump)')
rep(',gratis=0','')
rep(' const int branch=16;', '')
rep('||int(rng.s>>43&15)>=branch','')
rep(' const int join=0;','')
cut('   if(diff==WindowPenalty::forbidden||reject(diff)){\n    if(join','   if(!(m.type==2?fourPrec', '   if(diff==WindowPenalty::forbidden||reject(diff))continue;\n')
rep('Multi-Agent Collaboration Routing v23','Multi-Agent Collaboration Routing v24')
pre('  int span=limit+n;', '''  // Request u -> successor or predecessor -> v. The third cut
  // lies between the chosen cuts for a backward arc and outside
  // them for a forward arc. Vary its distance from either end.''')
pre('   double rem=room+h.dGi','''   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.''')
pre('   auto rescue=[&](double bump){','''   // The widening gate controls work only. Passing a pair still
   // requires the original draw after BOTH moves and penalties.''')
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
