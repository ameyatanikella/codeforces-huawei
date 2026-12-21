from pathlib import Path
from shrink import compact
import re,collections
exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
params={'DP':'10','MERIT':'.65','WR':'.92','ALT':'1','STA':'.49'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('Multi-Agent Collaboration Routing v25','Multi-Agent Collaboration Routing v26')
rep(' layers=5;origin=.7;recovery=2.2;\n','')
rep(' closure=1;\n','')
rep('static int closure,prevDepth;', 'static int prevDepth;')
rep('static double localW;static int alternate,pruneLoop;', 'static double localW;')
rep('alternate=1;pruneLoop=1;','')
rep('   if(alternate&&limit==n)z=z/2+(z%2?limit:0);','''   // Interleave forward and backward requests instead of spending
   // the final partial round only on outgoing links.
   if(limit==n)z=z/2+(z%2?limit:0);''')
rep('double q=closure?res[x]+bid[y]:scal*.55;', 'double q=res[x]+bid[y];')
rep('if(pruneLoop&&ix<=prevDepth)', 'if(ix<=prevDepth)')
rep('static ll oldKey[24];','static array<ll,3> oldKey[24];')
rep('oldKey[depth]=s.cost+s.Gi*366019LL+s.Ei*3780123LL;', 'oldKey[depth]={s.cost,s.Gi,s.Ei};')
rep('ll key=s.cost+h.dC+(s.Gi+h.dGi)*366019LL+(s.Ei+h.dEi)*3780123LL;', 'array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};')
cut('   if(gain>0){if(!precedenceBlock(s,h))continue;}', '    auto weak=', '''   if(gain>0){
    if(!precedenceBlock(s,h))continue;
    applyMove(s,h);w.update(s,h,p);return true;
   }
   // Treat one transition as provisional. Compare it with the price
   // of freeing both endpoints. This credit orders partial routes only.
   {
''')
rep('   if(gain>0){applyMove(s,h);w.update(s,h,p);return true;}\n','')
rep('    best=gain;more=h;remain=val;bound=max(bound,best-ceiling);continue;', '''    // Pass the uncredited score down. If the next step fails,
    // the inverse rotation will undo all of these changes.
    best=gain;more=h;remain=val;bound=max(bound,best-ceiling);''')
rep('  // room already includes the one random draw. Keep the best negative\n  // remainder above the search cutoff. No extra draw is made at depth.', '''  // room contains the one draw. No extra draw is made at depth.
  // A cap on continuation credit bounds the raw loss worth inspecting.''')
rep('   array<ll,3> key', '''   // Equal triples can be distinct routes. Pruning here is heuristic.
   array<ll,3> key''')
rep('    gain+=min(ceiling,weightR*opt);','    gain+=min(ceiling,weightR*opt);')
rep("     prevDepth=fraction>=origin?layers:0;", """     // Broaden early moves first. Longer chains appear gradually.
     prevDepth=fraction<origin?0:min(layers,1+int(layers*(fraction-origin)/.28));""")
rep("d+coin,price,pressure,fraction>=origin?layers:0","d+coin,price,pressure,prevDepth")
rep("  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);","""  bool top=depth==prevDepth;
  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],top?stepK:3);""")
rep("  int n=min(invK,nr[v]);","  int n=min(top?invK:3,nr[v]);")
rep("  for(int t=0;t<nextK&&span;++t){","  for(int t=0;t<(top?nextK:18)&&span;++t){")
# A precedence conflict has a necessary and sufficient crossing range.
base=s
exec(open('b15.py').read().rsplit('put("lab.cpp")',1)[0])
def span(a,b):
 i=s.index(a)
 return s[i:s.index(b,i)]
extract=span(' int loX=N,hiX=', ' int v=w.delta(s,m,old,no);').replace('  if(!releaseK)return false;\n','').replace('>=releaseK','>=1')
special=span('    bool left=t&1;int ax=', '   }else{\n    int z=')
special=special.replace('int ax=(t/2)%releaseK,sel=t/(2*releaseK);','int sel=t/2;').replace('hiY+1+ax:loX-ax','hiY+1:loX').replace('if(sel>=releaseK)', 'if(sel)').replace('int r=sel-releaseK;','int r=sel-1;')
s=base
rep(' if(!precedenceBlock(s,m))return false;\n int v=w.delta(s,m,old,no);',''' // The second rotation must put all offending X vertices to
 // the left of all offending Y vertices. Track their extremes.
'''+extract+' int v=w.delta(s,m,old,no);')
rep(' if(g>0){\n  bool top=depth==prevDepth;', ''' bool broken=hiX>=0;
 if(broken)g=cuts[1];
 if(g>0){
  bool top=depth==prevDepth;''')
i=s.index('  for(int t=0;t<(top?')
j=s.index('   int z=',i)
k=s.index('   if(h.a==m.a',j)
s=s[:i]+'''  int trials=broken?16:span?(top?nextK:18):0;
  for(int t=0;t<trials;t++){
   Move h;
   if(broken){
'''+special+'''   }else{
'''+''.join(' '+l+'\n' for l in s[j:k].replace('Move h;h.a','h.a').splitlines())+'''   }
'''+s[k:]
rep('    if(d+grant>bump){','    if(d+grant>bump&&precedenceBlock(s,m)){')
pre('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','''    if(!m.type&&int(rng.s>>38&15)<4){
     prevDepth=fraction<origin?0:min(layers,1+int(layers*(fraction-origin)/.28));
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;if(!win.total)offerBest(s);continue;
     }
    }''')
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
