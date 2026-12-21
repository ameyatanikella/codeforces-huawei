"""Freeze one implementation and retain both source forms relative to original v38."""
from common import *
import difflib
from fragments import fragments
from tree import tree
from batch import batch

def scarce(s,n=6,start='.54',width=720):
 s=fragments(s).replace('cap46=2048','cap46=256')
 i=s.index(' int slots46[');j=s.index('  --credit46;',i)
 s=s[:i]+''' int slots46[505]={},credit46=0;
 // Save only the altered interior prefix sets of a failed continuation.
 // The branch has a topological order. Its temporary window violations
 // are handled by the same per-position tests as all other proposals.
 void record(const State&s,const Move&m,int depth){
  if(!credit46||depth==prevDepth)return;
'''+s[j:]
 s=s.replace('credit46=amount46;','credit46=6;')
 s=sub(s,' double nextMerge=.625;',' double nextMerge='+start+';')
 s=sub(s,'    nextMerge+=.085;',f'    nextMerge+=(.975-{start})/{n};')
 s=sub(s,'    net.solve(b,deadline,max(0,net.n-960));',f'''    net.solve(b,deadline,max(0,net.n-{width}));
    fill_n(net.slots46,N,0);''')
 s=sub(s,'    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','''    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05),int(net.n*(1.-.97)));''')
 return s

def add_tree(s,n=16,maxlevel=4,keep=1):
 return tree(s).replace('atoi(envs("PARTS","16"))',str(n)).replace('atoi(envs("RANK46","4"))',str(maxlevel)).replace(' int mix46=atoi(envs("MIX46","0"));',' // Merge recent snapshots in a hierarchy of successively doubled spans.').replace('mix46&&level46%mix46?s:BEST','BEST').replace('atoi(envs("FINAL46","1"))',str(keep))

def freeze(name,s):
 s=s.replace('Routing v38.','Routing v46.')
 (d/(name+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v46.cpp')))
 release(name,s,extra='slots46 credit46 cap46 log46 window46 block46 parts46 depth46 level46 span46 lanes zeros'.split())
if __name__=='__main__':
 for arg in sys.argv[1:]:
  s=base()
  if 'arch' in arg:s=scarce(s)
  if 'tree' in arg:s=add_tree(s)
  if 'bi' in arg:s=add_tree(s,24,2,2)
  if 'vec' in arg:s=batch(s)
  freeze(arg,s)
