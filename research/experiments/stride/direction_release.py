import os
variant=os.environ['VARIANT']
projection=variant in ('projection','weak')
exec((Path(__file__).parent/('projection.py' if projection else 'mirror.py')).read_text())
start,period={'projection':('.45','.25'),'weak':('.36','.26'),'snap':('.38','.34'),'mirror':('.45','.25'),'fast':('.35','.18')}[variant]
if projection:
 change('double local=atof(envs("LOCAL",".47")),dis=atof(envs("DIS",".65")),cost=atof(envs("PRICE",".72"));', 'const double local='+('.22' if variant=='weak' else '.47')+',dis=.65,cost=.72;')
change('double reflect=atof(envs("FLIP",".45")),period=atof(envs("INTERVAL",".25"));\n double repr=atof(envs("REPRICE","0"));', '''// Reorient the walk at intervals, carrying earlier prefix routes along.
 double reflect='''+start+';')
change('reflect+=period;', 'reflect+='+period+';')
change('''    if(repr>0){
     edgePrices((1.-repr)*s.invQG+repr*BEST.invQG);makeCandidates();initQ(shortlist);prepareIncoming();
    }
''','' if variant!='snap' else '''    edgePrices(.8*s.invQG+.2*BEST.invQG);makeCandidates();initQ(shortlist);prepareIncoming();
''')
