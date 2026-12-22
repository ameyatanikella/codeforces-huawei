# vclaude = compass without the arch move and net-edge hints.
# Chosen on vc_dev ablation, confirmed once on vc_hold (see README.md).
import re
s=open('research/sources/former_names/solver_compass.cpp').read()
def cut(a,b):
 global s
 i=s.index(a);j=s.index(b,i);assert s.count(a)==1;s=s[:i]+s[j:]
def rep(a,b):
 global s
 assert s.count(a)==1,a;s=s.replace(a,b)
cut('// Take a candidate arc and carry','\n\nstruct Drift{')
rep('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))\n    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);\n','')
cut('\nstatic uint16_t netEdgeFreq','\nstruct Band{')
rep('mix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b))','mix*memory0.strength(a,b)')
s=re.sub(r'\n *if\(netEdgeTotal&&j!=m[^\n]*','',s)
rep('    buildNetEdges();\n','')
assert 'netEdge' not in s and 'archStart' not in s and '=arch(' not in s
open('research/sources/former_names/solver_vclaude.cpp','w').write(s)
