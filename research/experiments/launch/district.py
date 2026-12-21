t=tag
tag='plainboth'
exec((d/'forecast.py').read_text())
tag=t
s=s.replace('envs("DIR","2")','envs("DIR","1")')
s=s.replace('static double skip0=0;', (d/'district.inc').read_text()+'\nstatic double skip0=0;')
s=s.replace(' const double ramp=lose',' localTemp.reset(s);\n const double ramp=lose')
s=s.replace('    double rate=(accepted-last)/8192.0;', '    localTemp.observe(s,frac);\n    double rate=(accepted-last)/8192.0;')
s=s.replace('double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', 'double coin=(carry>=0?carry:coins[rng.next()&4095]/invT)*localTemp.threshold(s,m);')
