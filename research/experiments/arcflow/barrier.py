from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' double nextMerge=.625;',(d/'barrier.inc').read_text()+' double nextMerge=.625;')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&arcs&&!done&&frac>=nextSep){
    if(frac>=endSep)reunite();
    else if(!softened||!(iters&(cadence-1)))separate();
   }
   if(soft&&dual.mode''')
s=s.replace('   if(mainPass&&shortlist)net.save(s,frac);','   if(!softened&&mainPass&&shortlist)net.save(s,frac);')
s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge', '   if(!softened&&mainPass&&shortlist&&frac>=nextMerge')
s=s.replace('if(!m.type&&int(rng.s>>50','if(!softened&&!m.type&&int(rng.s>>50')
s=s.replace('\n closeWindows();\n offerBest(s);','\n reunite();\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_separator.cpp').write_text(s)
s=(d/'matched.py').read_text().replace("('p03','p10','p23')","('p02','p04','p05','p12','p15','p17','p18','p23','p25')").replace('for seed in (1,2,3)','for seed in (12345,)')
(d/'dense.py').write_text(s)
