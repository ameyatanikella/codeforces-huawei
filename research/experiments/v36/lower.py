exec(open('current.py').read())
exec(open('margnet.py').read())
exec(open('margapply.py').read())
rep('    static Band w;double now=BEST_F;','    static Band w;double now=BEST_F;')
add('    fprintf(stderr,"SCAN ','''    fprintf(stderr,"BRIDGE %lld %lld %lld %lld %.8f %d %d\\n",w.changed,w.extensions,w.setsMatched,w.closeCount,w.advanced,net.complete,net.used);''')
rep('  int width=244','  int width=244') if False else None
rep(' int width=244,degree=15',' int width=atoi(envs("WIDTH","244")),degree=atoi(envs("DEG","15"))')
rep('double cutoff=0.788;', 'double cutoff=atof(envs("CUT",".788"));')
rep('if(net.n)net.solve(cur,min(TL*.945,tm+TL*.028));','if(net.n)net.solve(cur,min(TL*.945,tm+TL*.036));')
