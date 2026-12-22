from pathlib import Path

d=Path(__file__).parent
src=(d/'reuse.cpp').read_text()
start=src.index('static bool chainStep(')
end=src.index('// Track connections',start)
f=src[start:end]
variants={
 'onewave':f.replace('int trials=span?nextK:0;','''// Scan the nearest cut on each side first. After two provisional
  // links, use the time for another root instead of widening this one.
  int trials=span?((prevDepth-depth>=2)?min(nextK,2*span):nextK):0;'''),
 'quota':f.replace(' if(depth==prevDepth)retried=false,extraSteps=8;', ''' static int visits;
 if(depth==prevDepth)retried=false,extraSteps=8,visits=0;
 if(visits>=8)return false;''').replace(' int old=w.before(m);',' int old=w.before(m);').replace(' if(v==w.forbidden)return false;',' if(v==w.forbidden)return false;\n ++visits;').replace(
 '  if(backup.b&&!retried){','  if(backup.b&&!retried&&best-second<.26*scal){'),
 'closefirst':f.replace('    if(depth&&extraSteps){','''    // A large positive closure is a useful move in its own right.
    // Save speculative reopening for low-margin closures.
    if(depth&&extraSteps&&gain<.18*scal){'''),
}
for name,c in variants.items():
    s=src[:start]+c+src[end:]
    assert s!=src
    (d/(name+'.cpp')).write_text(s)
    cpu=s.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (d/(name+'_cpu.cpp')).write_text(cpu)
