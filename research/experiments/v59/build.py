from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=atof(envs("BEGIN",".45")), stride=atof(envs("STRIDE",".032"));
 int depthDP=atoi(envs("KEEP","512"));
 int rule=atoi(envs("RULE","1"));''')
s=s.replace('nextMerge+=.085;', 'nextMerge+=stride;').replace('net.n-960','net.n-depthDP')
s=s.replace('if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B)', 'if(BEST_F>f+1e-12&&(rule==2||BEST_F-s.F()+pressure*win.total>(price-1)*(BEST.cost-s.cost)*INV_B))')
s=s.replace('    w.apply(cur,rng,TL*.98);','    w.width=atoi(envs("BW","100"));w.apply(cur,rng,TL*.98);')
s=s.replace('   double cutoff=.82;','   double cutoff=atof(envs("CUT",".82"));')
s=s.replace('    State b=BEST;', '''    State b=BEST;
    if(rule==3&&s.cost<=B&&s.F()>BEST_F)b=s;''')
s=s.replace('if(f>best)best=f,end=k,idx=q;', 'if(f>best||k==N-1&&end<0)best=f,end=k,idx=q;')
s=s.replace('if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);','if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>BEST_F)s.init(ans),offerBest(s);')
Path('research/sources/former_names/solver_v59.cpp').write_text(s)
