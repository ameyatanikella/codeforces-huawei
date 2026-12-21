if globals().get('useMentor'):
 add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc("mentor").replace(',maximum=0,worst=0','').replace('  double until=elapsed()+45.;',''))
 rep('net.frequencies();static Band w;w.apply(st,rng,t+TL);', 'net.frequencies();static Band w;w.mentor(st,rng);return 0;')
 add('   if(tm<z.early||tm>z.late','   choices=expand(a,h,choices,tm,v);')
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('openings'))
rep('   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);\n  }','   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);\n  }\n  options(l,r,rev);')
add('    if(expires==at)choices={},choices.mark(w);','    choices=expand(a,heads,choices,at,v);')
# Largest allowed subset (126) at full user-configurable beam widths.
s=s.replace('W*(K+M/2+3)','W*M')
