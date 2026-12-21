exec(open('twins0.py').read())
add('static State stash',inc("strand"))
add(' for(;;iters++){',' Strands pack;')
rep('    if((iters&8191)==0)updateCoalitions(s,rng);', '''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(soft&&fraction>=pack.begin&&!(iters&(pack.period-1)))pack.sweep(s,rng);''')
rep('    double target=factor*','    double target=(pack.n&&soft?pack.kick:1.)*factor*')
rep('   }else if(!quick(s,rng,m))continue;', '''   }else if(pack.n&&soft&&int(rng.s>>35&15)<pack.fraction){
    if(!pack.draw(s,rng,m))continue;
   }else if(!quick(s,rng,m))continue;''')
rep(' BADN=0;\n}', ''' if(pack.draws)fprintf(stderr,"LOCK %lld %lld %g\\n",pack.draws,pack.visited,pack.visited/pack.sum);
 BADN=0;
}''')
