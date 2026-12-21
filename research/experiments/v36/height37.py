"""A k-almost-increasing permutation of variable length pieces."""
def height37():
 add(' int cutbin[W*(K+8)];', r'''
 int inventory=atoi(envs("CROSSMAX","4")),admit=atoi(envs("FILL","1"));
 double taxShift=atof(envs("CROSSPAY",".4"));
 static int debt(Mask ready,int layer){return (ready&prefix(layer)).count();}''')
 add('    int base=heads.first();',r'''    Mask late=a&prefix(k+1);
    int cross=late.count();
    // All late pieces can be used to avoid growing the discrepancy.
    if(admit&&cross<=9)choices=choices|late;''')
 add('     int g=gaps+int(i&&a.has(i-1))+int(a.has(i+1))-1;',r'''     int height=cross-int(i<=k);
     if(height>inventory)continue;''')
 rep('double fit=d-ev*g+noise0[rng.next()&4095];', 'double fit=d-ev*(g+taxShift*height)+noise0[rng.next()&4095];')
