# Move the annealing clock forward based on mixing, with a
# maximum initial residence time when very few jobs can turn over.
exec((Path(__file__).parent/'drift.py').read_text())
change('atof(envs("SENS",".65"))','atof(envs("SENS",".92"))')
change('atof(envs("GOAL","1."))','atof(envs("GOAL","1.1"))')
change('atoi(envs("TAU","8"))','atoi(envs("TAU","15"))')
inject(' double reflect=.45;',''' double front=atof(envs("FRONT",".14")),back=atof(envs("BACK",".76"));
 double f0=atof(envs("F0",".28")),f1=atof(envs("F1",".72")),now=0.;
 double meters=0,startMove=0,priorElapsed=0;
 double flux=atof(envs("FLUX",".55"));
 int trim=atoi(envs("TRIM","0"));''')
change('double frac=(t-start)*invDur;fraction=frac;', '''double frac=(t-start)*invDur;
   if(mainPass&&shortlist){
    // Blend time spent with measured successor changes. Limit the
    // effect of a low-mobility start and keep the clock monotone.
    if(frac<front){
     double y=frac/front;
     double movement=min(1.,meters/65.);
     now=max(now,f0*clamp(y+flux*y*(1.-y)*(movement-y)*2.,0.,1.));
    }else if(frac<back)now=f0+(f1-f0)*(frac-front)/(back-front);
    else now=f1+(1.-f1)*(frac-back)/(1.-back);
    frac=now;
   }
   fraction=frac;''')
change('    double goal=N*(1-exp(-kept*target*8192/N));','''    meters+=double(changes)/N;
    double goal=N*(1-exp(-kept*target*8192/N));''')
change('double nextMerge=.625;','double nextMerge=atoi(envs("TRIM","0"))?.735:.625;')
change('nextMerge+=.085;', 'nextMerge+=trim?.115:.085;')
