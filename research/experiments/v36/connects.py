exec(open('islands.py').read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('connects'))
rep('  int m=units;\n  Line*x=front', '  int m=units;anticipate(m);\n  Line*x=front')
rep('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     if(fit<floor-margin&&n>width/2&&h!=0)continue;
     fit+=bonus*advantage(m,i,tail);
     if(fit<floor&&n>width/2&&h!=0)continue;''')
