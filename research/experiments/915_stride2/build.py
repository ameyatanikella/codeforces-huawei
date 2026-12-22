from pathlib import Path
import sys
d=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
s=(d.parent/'915_chain_throughput/reuse.cpp').read_text()
def thin(s,cond):
 return s.replace('   int z=limit==n?',f'   if({cond})break;\n   int z=limit==n?')
def echo(s):
 return s.replace(' Ring mem[505][505];',' Ring mem[505][505];Way tail[505],head[505];').replace('  h.way[0]={u.x,u.y,tide.at};','  tail[u.i]=head[u.j]=h.way[0]={u.x,u.y,tide.at};').replace('  for(int v=0;v<n;v++){\n   auto q=h.way[v];\n   if(!q.when)break;', '''  for(int v=0;v<4;v++){
   auto q=v<2?h.way[v]:v==2?(mirrored?head[a]:tail[a]):(mirrored?tail[b]:head[b]);
   if(!q.when||(v>=2&&(q.when==h.way[0].when||q.when==h.way[1].when||tide.at-q.when>1024)))continue;''')
v={'memo':base,'wide':thin(s,'t==8&&more.b&&best>-.06*scal'),'funnel':thin(s,'t==10&&(retried||extraSteps<7||best>0)'),'echo':thin(echo(s),'t==14&&more.b'),'lean':thin(s,'t==6&&more.b&&depth<prevDepth')}
def build(v,names):
 for name in names:
  code=v[name]
  (d/(name+'.cpp')).write_text(code)
  cpu=code.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
  assert cpu!=code
  cpu=cpu.replace('purse.reset();closeWindows();\n offerBest(s);','fprintf(stderr,"%ld %ld %d\\n",iters,accepted,tide.at);purse.reset();closeWindows();\n offerBest(s);')
  (d/(name+'_cpu.cpp')).write_text(cpu)
if __name__=='__main__':build(v,sys.argv[1:])
