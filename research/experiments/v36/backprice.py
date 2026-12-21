exec(open("learned.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('backprice'))
add('  Line*x=front,*y=after;','  guide(s,l,r,rev);')
rep('    Mask choices=(heads|job[v].pref)&a;', '''    Mask choices=(heads|job[v].pref)&a;
    if(opened)choices=choices|(a&advice[v][at].list);''')
add('     if(done&&i==k)fit=max(fit,low+.17);','''     if(tail)fit+=rely*advice[i][at+z.len].ask(tail,job,z,accuracy);''')
