from pathlib import Path
from shrink import compact
import re,collections
exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
params={'DP':'7','MERIT':'.65','WR':'.92'}
s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
rep('Multi-Agent Collaboration Routing v25','Multi-Agent Collaboration Routing v26')
rep(' layers=5;origin=.7;recovery=2.2;\n','')
rep(' closure=1;\n','')
rep('static int closure,prevDepth;', 'static int prevDepth;')
rep('static double localW;static int alternate,pruneLoop;', 'static double localW;')
rep('alternate=0;pruneLoop=1;','')
rep('   if(alternate&&limit==n)z=z/2+(z%2?limit:0);\n','')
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
rep('     if(chainStep(s,win,m,d+coin,price,pressure,fraction>=origin?layers:0))','     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth))')
s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
put('release.cpp')
