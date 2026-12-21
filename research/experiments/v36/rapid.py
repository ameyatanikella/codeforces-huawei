exec(open('band.py').read())
rep('struct Ed{double f;', 'struct Ed{double raw,f;')
rep('pool[num++]={d,h,j,(short)i,(short)g};','pool[num++]={d,d,h,j,(short)i,(short)g};')
rep('if(d>c.f)c.src=j,c.f=d;','if(d>c.f)c.src=j,c.raw=c.f=d;')
cut('    // Retrieve the unperturbed transition', '    t.rem.del(i);','    t.value=c.raw;\n')
rep('envs("WIDTH","256")','envs("WIDTH","600")')
rep('envs("ALPHA",".8")','envs("ALPHA",".24")')
rep('envs("GROUP","2")','envs("GROUP","1")')
rep('envs("CUT",".62")','envs("CUT",".845")')
rep('static Band w;w.apply(cur,rng,TL*.954);', '''static Band w;double now=BEST_F;
    w.apply(cur,rng,TL*.961);
    fprintf(stderr,"SCAN %lld %lld %lld %.9f %.9f\\n",w.calls,w.visits,w.won,100*exp(now)/U,100*exp(BEST_F)/U);''')
rep('const double f=.959','const double f=.966')
