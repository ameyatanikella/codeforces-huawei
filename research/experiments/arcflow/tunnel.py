from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static State BEST;', 'static bool bending=false;\nstatic State BEST;')
s=s.replace('static void offerBest(const State&s){\n if(s.cost>B)return;', 'static void offerBest(const State&s){\n if(s.cost>B||bending)return;')
s=s.replace(' double nextMerge=.625;', (d/'tunnel.inc').read_text()+' double nextMerge=.625;')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>=nextMap){
    rescale(strength*clamp(2.*(finish-frac)/(finish-low),0.,1.));
    nextMap=frac>=finish?2.:min(finish,max(frac+.068,(finish+low)*.5));
   }
   if(soft&&dual.mode''')
s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge', '   if(!bending&&mainPass&&shortlist&&frac>=nextMerge')
s=s.replace('\n closeWindows();\n offerBest(s);','\n if(bending)rescale(0.);\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_tunnel.cpp').write_text(s)
