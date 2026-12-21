exec((Path(__file__).parent/'mirror.py').read_text())
change('double reflect=atof(envs("FLIP",".45")),period=atof(envs("INTERVAL",".25"));\n double repr=atof(envs("REPRICE","0"));', '''// Reorient the walk at intervals, carrying all earlier prefix routes along.
 double reflect=.45;''')
change('reflect+=period;', 'reflect+=.25;')
change('''    if(repr>0){
     edgePrices((1.-repr)*s.invQG+repr*BEST.invQG);makeCandidates();initQ(shortlist);prepareIncoming();
    }
''','')
