exec(open("preferences.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('support'))
add('  Line*x=front,*y=after;','  support(rev);')
rep('    int base=heads.first();','''    int base=heads.first();
    if(kind0&8)choices=choices|(a&Mask{heads.a<<1,(heads.b<<1)|(heads.a>>63)});
    if(kind0&16)choices=choices|(a&endOut[v]);
    if((kind0&4)&&!a.has(v==m?0:v+1)){
     Mask ok=choices&endOut[v];
     if(ok)choices=ok;
    }''')
add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     if(tail){
      double due=liability(tail,i,m);
      if(due>=maxDebt)continue;
      fit-=fine*due;
     }''')
