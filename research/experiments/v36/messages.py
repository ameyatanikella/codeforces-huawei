exec(open('islands.py').read())
add(' void scan(State&s,RNG&rng',inc('messages'))
add('  Line*x=front,*y=after;', '  prices(m);')
rep('double fit=d-ev*g+noise0[rng.next()&4095];', '''double f=t.rank+logz[i]-logz[k]+shadow[k][i];
     double fit=d-ev*g+noise0[rng.next()&4095]+weight0*clamp(f,-2.,2.);
     if(collision&&tail&&i+1<m&&!tail.has(i+1))fit-=collision;''')
rep('route[k][j]={(short)c.src,(short)i};t.value=c.raw;','route[k][j]={(short)c.src,(short)i};t.value=c.raw;t.rank+=logz[i]-logz[k];')
