from pathlib import Path
from shrink import compact
import re,collections
exec(Path('build14.py').read_text().replace('build13.py','build12.py').split("\nPath('lab.cpp')")[0])
params={'TOLL':'.15','CHANCE':'4','KEEP':'1.4'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
s=s.replace(' long n4=0;','').replace('  if(m.type==2)++n4;','')
s=s.replace('long totals[6]={},progress[6]={},epoch[6]={};','')
s=s.replace('    int ix=min(5,int(frac*6));totals[ix]+=accepted-last;progress[ix]+=changes;epoch[ix]++;','')
s=s.replace('   double val=BEST_F;','').replace('   double start=BEST_F;','')
s=s.replace('int loops=0,count=0;','int loops=0;').replace('loops++;count+=x;','loops++;')
s=s.replace('static int extended=0;','').replace('extended=1;','').replace(' if(extended){',' {')
s=s.replace('static void initQ(unsigned sh){','static void initQ(unsigned sh){\n for(int i=0;i<=N;i++)junction[i][N]=junction[N][i]=0;')
s=s.replace('static int trust[505],preceding[505],active','static int trust[505],active').replace('preceding[b]=a;','').replace('preceding[s.p[0]]=-1;','')
s=s.replace(' const int local=0,burst=0;','').replace('    if(mainPass&&iters&&(iters&2097151)==0&&burst)edgePrices(s.invQG);','')
s=s.replace('const int sched=0;','')
replace_section('   if(mainPass){\n    if(sched==1)','   if(N>=20&&(iters&16383)==0)')
replace_section('  if(local && shortlist','if(shortlist && (rng.s>>60)<(unsigned)mode){','  ')
s=s.replace('static void anneal(','''// Feedback is based on how many successors actually changed within each
// 8192-step batch as well as the number of accepted proposals.
static void anneal(''')
s=s.replace('static void rerank(','''// Reprice outgoing arcs using scarcity, displacement and edge survival.
static void rerank(''')
s=s.replace('static uint32_t junction', '''// A sum of three gains fits in 19 bits. Three risks fit in 12 bits.
static uint32_t junction''')
s=s.replace('int main(){','// Multi-Agent Collaboration Routing v23. One instance per process.\nint main(){')
s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
Path('candidate.cpp').write_text(s)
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
