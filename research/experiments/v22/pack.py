from pathlib import Path
from shrink import compact
import re,collections
exec(Path('build18.py').read_text().split('\nPath("lab.cpp")')[0])
params={"TOLL":".45","FEE":".6","TAX":".07"}
s=s[:s.index('static void commonInterval')]+s[s.index('static void exactBudget'):]
s=s.replace('incoming.resize(N);','incoming.assign(N,{});').replace(',diverse;',';')
s=s.replace('static int extended=0;','').replace(' extended=1;','').replace(' if(extended){',' {')
s=s.replace('static void initQ(unsigned sh){','static void initQ(unsigned sh){\n for(int i=0;i<=N;i++)junction[i][N]=junction[N][i]=0;')
s=s.replace('if(b<0&&PREFN[a]&&','if(b<0&&!orientation[a]&&PREFN[a]&&')
s=s.replace('   int n=0,c=0;\n   double was=BEST_F;\n','').replace('    c+=splice(cur,bank[i],TL*end,limit,1);\n    n++;','    splice(cur,bank[i],TL*end,limit,1);')
s=re.sub('^ *if\\(getenv\\("LOG"\\).*?\n','',s,flags=re.M)
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=s.replace('4.75/5.8','4.75/4.92')
s=s.replace('static void corridor(','''// Refresh the legal slot range with all other positions held fixed. Prefixes
// count jobs already pushing against either bound. These are proposal hints.
static void corridor(''')
s=s.replace('static void rerank(','''// Score two ways of forcing u -> v, moving v toward u or u toward v.
// Rows can name a source or a destination. The direction bit survives until sampling.
static void rerank(''')
s=s.replace('static inline bool four(','''// Exchanging separated blocks X M Y -> Y M X costs det(V(M+Y), V(X+M)),
// where V holds output length and total input price. No internal edges change.
static inline bool four(''')
s=s.replace('static uint32_t junction', '''// Three gains sum to at most 300000. Three risks sum to at most 3000.
// Use 19 low bits for gain and add all old and all new arcs separately.
static uint32_t junction''')
s=s.replace('  for(int k=l+1;k<end;++k){','''  // swept[k] counts all changed pair products whose right index in A is k.
  for(int k=l+1;k<end;++k){''')
s=s.replace('static void anneal(','''// The search can temporarily violate windows. The incumbent cannot.
static void anneal(''')
s=s.replace('int main(){','// Multi-Agent Collaboration Routing v22. One instance, one process.\nint main(){')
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
