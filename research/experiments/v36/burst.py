exec(open('twins0.py').read())
add('static State stash',inc('burst'))
rep(' double fraction=0;', ' Burst burst;double fraction=0;')
rep('   }else if(!quick(s,rng,m))continue;', '''   }else if(soft&&fraction>=burst.from&&(rng.s>>40&255)<256*burst.prop){
    if(!burst.draw(s,rng,m,accepted,invT,price,pressure*min(16,win.total),lose+fraction*fraction*ramp,fraction,carry))continue;
   }else if(!quick(s,rng,m))continue;''')
rep('double target=factor*','double target=(soft&&frac>=burst.from?burst.allow:1.)*factor*')
rep(' BADN=0;\n}', ''' if(burst.visits)fprintf(stderr,"BURST %ld %ld %ld %ld\\n",burst.pairs,burst.visits,burst.tests,burst.skips);
 BADN=0;
}''')
