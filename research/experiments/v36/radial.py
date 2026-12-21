exec(open("rolling.py").read())
add('static void anneal',inc('radial'))
rep('   }else if(!quick(s,rng,m))continue;', '''   }else if(int(rng.s>>48&15)<chance+rays){
    if(!radial(s,rng,m,invT,price))continue;
   }else if(!quick(s,rng,m))continue;''')
