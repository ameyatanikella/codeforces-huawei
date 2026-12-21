def suffixguide():
    add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('../v37/suffix'))
    rep('Line{\n  Mask rem,due;int tm,last;unsigned hash;double value;', 'Line{\n  Mask rem,due;int tm,last;unsigned hash;double value,used;')
    rep('  x[0]={prefix(m),prefix(m),0,m,0,0};','  if(guide)relax();\n  x[0]={prefix(m),prefix(m),0,m,0,0,0};')
    add('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     if(guide){
      double q=tailV[at+z.len][i];
      if(q<none/2)continue;
      fit+=guide*clamp(q+row[i]-t.used-debited[i]-normal[k],-clip,clip);
     }''')
    add('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '    if(guide)t.used+=debited[i];')
