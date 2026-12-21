t=tag
tag='plainboth'
exec((d/'forecast.py').read_text())
tag=t
s=s.replace('envs("DIR","2")','envs("DIR","1")')
s=s.replace('static double skip0=0;', (d/'weights.inc').read_text()+'\nstatic double skip0=0;')
s=s.replace(' double nextMerge=.625;', ''' bool shift=soft&&!BEST.p.empty();
 if(shift)reprice.begin();
 double nextMerge=.625;''')
s=s.replace('   if(soft&&dual.mode', '''   if(shift&&frac*reprice.rounds>=reprice.phase*reprice.stop){
    bool end=frac>=reprice.stop;
    reprice.change(s,win,end);
    if(end)shift=false;
    high=-numeric_limits<double>::infinity();
   }
   if(soft&&dual.mode''')
s=s.replace(' closeWindows();\n offerBest(s);',' if(shift)reprice.change(s,win,true);\n closeWindows();\n offerBest(s);')
assert s.count('reprice.change')==2
