exec(open('base.py').read())
s=Path('release.cpp').read_text()
pre('static int distant,lengths,limitF;', '''static int ndc;''')
rep('  int trials=(span?limitF:0)+2*distant*lengths;', '  int trials=(span?limitF:0)+2*distant*(depth>=ndc?lengths:0);')
rep(' distant=3;lengths=1;limitF=30;', ''' const int amount=atoi(envs("ALT","3")),delay=atoi(envs("DEP","0")),beginK=atoi(envs("PCT","62"));
 const int spend=atoi(envs("MAX","30"));distant=amount;lengths=1;limitF=30;ndc=delay;''')
rep('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   lengths=frac*100>=beginK;limitF=lengths?spend:30;''')
rep(' const double recoverW=.35,relaxAt=.46;', ' const double recoverW=.35,relaxAt=atof(envs("OPEN",".46"));')
put('lab.cpp')
