from pathlib import Path
a=Path('research/experiments/v72/build.py').read_text()
b=Path('research/experiments/v65/build.py').read_text()
exec(a[:a.index("Path('research/sources/former_names/solver_v72.cpp')")])
exec(b[b.index('s=s.replace'):b.index("Path('research/sources/former_names/solver_v65.cpp')")])
s=s.replace(' double nextPrice=.08;', ''' double nextPrice=.08;
 int feedback=atoi(envs("FEEDBACK","0"));
 double signal=0;''')
s=s.replace('    priceQuality(1+amp*(1-step*step)*wave);','''    if(feedback&&!BEST.p.empty()&&frac>.48){
     double q=log(max(1.,anchorQ+BEST.G)/max(1.,anchorQ+s.G));
     double bill=(s.cost-BEST.cost)*INV_B+.002*(s.E-BEST.E);
     signal=.82*signal+.18*tanh((q-bill)*125);
     wave=.3*wave+feedback*signal;
    }
    priceQuality(1+amp*(1-step*step)*wave);''')
Path('research/sources/former_names/solver_v74.cpp').write_text(s)
