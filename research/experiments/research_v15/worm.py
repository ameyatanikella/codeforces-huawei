from build import *
s=replace(src,'static void anneal(',P('worm.inc').read_text()+'\nstatic void anneal(')
s=replace(s,'const bool mainPass = heat > 0.5;', '''const bool mainPass = heat > 0.5;
    int freq=atoi(envs("FREQ","512")), length=atoi(envs("LEN","128"));
    double cut=atof(envs("CUT","1")),temp=atof(envs("TEMP",".72"));
    int restore=atoi(envs("ARM","1"));''')
s=replace(s,'invT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));','''invT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));
            if (mainPass && shortlist && !(iters % freq) && frac>.18 && restore>=0 && s.cost<=B)
                excursion(s,win,rng,shortlist,invT,price,soft,pressure,length,cut,temp,restore);''')
s=replace(s,'BADN = 0;\n\tif (VERBOSE)', '''BADN = 0;
    if(VERBOSE&&mainPass)fprintf(stderr,"arc %ld %ld %ld\\n",excursions,hops,wins);
    if (VERBOSE)''')
P('worm.cpp').write_text(s)
