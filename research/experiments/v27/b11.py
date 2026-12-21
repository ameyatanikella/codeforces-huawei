exec(open("b10.py").read().rsplit('put("lab.cpp")',1)[0])
pre(' const double lose=2.4;', ''' const double amp=atof(envs("AMP",".23")),turns=atof(envs("CYC","8")),edgeAmp=atof(envs("EAMP","0")),carryP=atof(envs("CP","1"));''')
rep('    else if(mu0>0.0)price=1.0+mu0*max(0.0,1.0-1.2*frac);', '''    else if(mu0>0.0)price=1.0+mu0*max(0.0,1.0-1.2*frac);
    // Traverse the support lines of the cost/gain frontier. Finish at unit price.
    double wave=sin(6.283185307179586*turns*frac)*clamp(8.0*(.87-frac),0.,1.);
    price*=1.0+amp*wave+edgeAmp*clamp(9*(.83-frac),0.,1.);''')
rep('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth))', 'if(chainStep(s,win,m,d+coin*carryP,price,pressure,prevDepth))')
s=s.replace('"BACK","12"','"BACK","0"')
put("lab.cpp")
